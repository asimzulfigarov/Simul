#!/usr/bin/env python3
"""
ReactiveAgents Animated Visualizer.

Reads a scenario JSON file and, optionally, a simulation log JSON file produced
by demo_runner. Without --log it shows a static scenario preview.
"""

import argparse
import json
import math
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

import matplotlib.patches as mpatches
import matplotlib.pyplot as plt
import matplotlib.transforms as mtransforms
import numpy as np
from matplotlib.animation import FuncAnimation


INTENT_COLORS = {
    "unknown": "#4CAF50",
    "crossing": "#2196F3",
    "continuing": "#4CAF50",
    "waiting": "#FF9800",
    "yielding": "#FF5722",
    "evading": "#F44336",
    "stopped": "#9E9E9E",
}

INTENT_LABELS = {
    "unknown": "moving",
    "crossing": "crossing",
    "continuing": "moving",
    "waiting": "WAITING",
    "yielding": "YIELDING",
    "evading": "EVADING!",
    "stopped": "stopped",
}


def load_json(path: Path) -> Dict[str, Any]:
    with path.open("r", encoding="utf-8") as handle:
        return json.load(handle)


def compute_axis_limits(scenario: Dict[str, Any], log: Dict[str, Any]) -> Tuple[float, float, float, float]:
    all_x: List[float] = []
    all_y: List[float] = []
    for frame in log["frames"]:
        all_x.append(frame["ego_x"])
        all_y.append(frame["ego_y"])
        for agent in frame["agents"]:
            all_x.append(agent["x"])
            all_y.append(agent["y"])
    for agent in scenario.get("agents", []):
        goal = agent.get("goal", {})
        if goal:
            all_x.append(goal.get("x", 0.0))
            all_y.append(goal.get("y", 0.0))
    margin = 3.0
    return min(all_x) - margin, max(all_x) + margin, min(all_y) - margin, max(all_y) + margin


def draw_static_scene(ax: Any, scenario: Dict[str, Any]) -> None:
    scene = scenario.get("scene", {})
    for crosswalk in scene.get("crosswalks", []):
        center = crosswalk["center"]
        rect = mpatches.Rectangle(
            (center["x"] - crosswalk["width"] / 2, center["y"] - crosswalk["length"] / 2),
            crosswalk["width"],
            crosswalk["length"],
            fill=True,
            facecolor="#FFF9C4",
            edgecolor="#F9A825",
            linestyle="--",
            linewidth=2,
            alpha=0.6,
            zorder=1,
        )
        ax.add_patch(rect)
        ax.text(
            center["x"],
            center["y"] - crosswalk["length"] / 2 - 0.3,
            "CROSSWALK",
            ha="center",
            va="top",
            fontsize=7,
            color="#F9A825",
            fontweight="bold",
        )

    for corridor in scene.get("corridors", []):
        start = corridor["start"]
        end = corridor["end"]
        width = corridor.get("width", 2.5)
        length = math.hypot(end["x"] - start["x"], end["y"] - start["y"])
        angle = math.degrees(math.atan2(end["y"] - start["y"], end["x"] - start["x"]))
        cx = (start["x"] + end["x"]) / 2
        cy = (start["y"] + end["y"]) / 2
        rect = mpatches.Rectangle(
            (-length / 2, -width / 2),
            length,
            width,
            fill=True,
            facecolor="#E3F2FD",
            edgecolor="#1565C0",
            linewidth=1.5,
            alpha=0.4,
            zorder=1,
        )
        rect.set_transform(mtransforms.Affine2D().rotate_deg(angle).translate(cx, cy) + ax.transData)
        ax.add_patch(rect)
        ax.text(cx, cy, "CORRIDOR", ha="center", va="center", fontsize=7, color="#1565C0", fontweight="bold", alpha=0.7)

    for agent in scenario.get("agents", []):
        goal = agent.get("goal")
        if not goal:
            continue
        color = "#FF9800" if agent.get("type") == "cyclist" else "#4CAF50"
        ax.scatter([goal["x"]], [goal["y"]], marker="*", s=200, color=color, zorder=5, alpha=0.8)
        ax.text(goal["x"] + 0.2, goal["y"] + 0.2, "GOAL", fontsize=7, color=color, fontweight="bold")


class EgoVehicle:
    def __init__(self, ax: Any):
        self.length = 2.0
        self.width = 0.9
        self.ax = ax
        self.rect = mpatches.FancyBboxPatch(
            (-self.length / 2, -self.width / 2),
            self.length,
            self.width,
            boxstyle="round,pad=0.1",
            facecolor="#EF5350",
            edgecolor="#B71C1C",
            linewidth=2,
            zorder=6,
        )
        ax.add_patch(self.rect)
        self.arrow = ax.annotate("", xy=(0, 0), xytext=(0, 0), arrowprops={"arrowstyle": "-|>", "color": "#B71C1C", "lw": 2}, zorder=7)
        self.label = ax.text(0, 0, "EGO", fontsize=7, color="white", ha="center", va="center", fontweight="bold", zorder=8)
        self.speed_label = ax.text(0, 0, "", fontsize=6, color="#B71C1C", ha="center", zorder=8)

    def update(self, frame: Dict[str, Any]) -> None:
        x, y = frame["ego_x"], frame["ego_y"]
        vx, vy = frame["ego_vx"], frame["ego_vy"]
        speed = frame["ego_speed"]
        yaw = math.atan2(vy, vx) if speed > 0.01 else 0.0
        self.rect.set_transform(mtransforms.Affine2D().rotate(yaw).translate(x, y) + self.ax.transData)
        arrow_len = min(speed * 0.4, 3.0)
        self.arrow.set_position((x, y))
        self.arrow.xy = (x + arrow_len * math.cos(yaw), y + arrow_len * math.sin(yaw))
        self.label.set_position((x, y))
        self.speed_label.set_position((x, y - 0.8))
        self.speed_label.set_text(f"{speed:.1f} m/s")
        self.rect.set_facecolor("#EF9A9A" if frame.get("ego_decelerating") else "#EF5350")


class AgentVisual:
    def __init__(self, ax: Any, agent_id: int, agent_type: str):
        self.id = agent_id
        self.type = agent_type
        self.radius = 0.5 if agent_type == "cyclist" else 0.3
        self.base_color = "#FF9800" if agent_type == "cyclist" else "#4CAF50"
        self.circle = plt.Circle((0, 0), self.radius, color=self.base_color, zorder=6, alpha=0.9)
        ax.add_patch(self.circle)
        self.intent_label = ax.text(
            0,
            0,
            "",
            fontsize=7,
            ha="center",
            va="bottom",
            fontweight="bold",
            zorder=8,
            bbox={"boxstyle": "round,pad=0.2", "facecolor": "white", "alpha": 0.7, "edgecolor": "none"},
        )
        self.speed_label = ax.text(0, 0, "", fontsize=6, ha="center", va="top", color="#555555", zorder=8)
        self.trail_x: List[float] = []
        self.trail_y: List[float] = []
        (self.trail_line,) = ax.plot([], [], color=self.base_color, alpha=0.3, linewidth=1.5, zorder=4)

    def update(self, agent: Dict[str, Any]) -> None:
        x, y = agent["x"], agent["y"]
        intent = agent.get("intent", "unknown")
        hesitation = agent.get("hesitation", 0.0)
        speed = agent.get("speed", 0.0)
        self.circle.set_center((x, y))
        color = INTENT_COLORS.get(intent, self.base_color)
        if intent in ("waiting", "yielding") and hesitation > 0:
            red = int(0x4C + hesitation * (0xF4 - 0x4C))
            green = int(0xAF + hesitation * (0x44 - 0xAF))
            blue = int(0x50 + hesitation * (0x36 - 0x50))
            color = f"#{red:02X}{green:02X}{blue:02X}"
        self.circle.set_facecolor(color)
        self.intent_label.set_position((x, y + self.radius + 0.15))
        self.intent_label.set_text(INTENT_LABELS.get(intent, intent))
        self.intent_label.set_color(INTENT_COLORS.get(intent, "#333333"))
        self.speed_label.set_position((x, y - self.radius - 0.1))
        self.speed_label.set_text(f"{speed:.2f} m/s")
        self.trail_x.append(x)
        self.trail_y.append(y)
        if len(self.trail_x) > 25:
            self.trail_x.pop(0)
            self.trail_y.pop(0)
        self.trail_line.set_data(self.trail_x, self.trail_y)


def create_info_panel(fig: Any, scenario: Dict[str, Any], metrics: Dict[str, Any]) -> Any:
    ax_info = fig.add_axes([0.78, 0.1, 0.20, 0.8])
    ax_info.axis("off")
    name = scenario.get("name", "scenario")
    ax_info.text(0.05, 0.97, name.replace("_", "\n"), transform=ax_info.transAxes, fontsize=9, fontweight="bold", va="top", color="#212121")
    ax_info.text(0.05, 0.82, "METRICS", transform=ax_info.transAxes, fontsize=8, fontweight="bold", color="#757575")
    labels = [
        ("Min clearance", f"{metrics.get('minimum_clearance', 0):.2f} m"),
        ("Collisions", str(metrics.get("collision_count", 0))),
        ("Hesitations", str(metrics.get("hesitation_events", 0))),
        ("Yielding", str(metrics.get("yielding_events", 0))),
        ("Crossings", str(metrics.get("crossing_completions", 0))),
        ("Latency", f"{metrics.get('average_update_latency_us', 0):.2f} us"),
    ]
    for i, (label, value) in enumerate(labels):
        y = 0.76 - i * 0.09
        ax_info.text(0.05, y, label, transform=ax_info.transAxes, fontsize=7, color="#616161")
        color = "#F44336" if label == "Collisions" and value != "0" else "#1565C0"
        ax_info.text(0.95, y, value, transform=ax_info.transAxes, fontsize=7, fontweight="bold", ha="right", color=color)
    ax_info.text(0.05, 0.28, "LEGEND", transform=ax_info.transAxes, fontsize=8, fontweight="bold", color="#757575")
    for i, (color, label) in enumerate([("#4CAF50", "moving freely"), ("#FF9800", "waiting"), ("#FF5722", "yielding"), ("#F44336", "evading"), ("#EF5350", "ego vehicle")]):
        y = 0.22 - i * 0.07
        ax_info.add_patch(mpatches.Circle((0.08, y + 0.015), 0.04, transform=ax_info.transAxes, color=color, zorder=5))
        ax_info.text(0.18, y, label, transform=ax_info.transAxes, fontsize=7, va="bottom", color="#424242")
    return ax_info


def animate_scenario(scenario_path: Path, log_path: Path, output: Optional[Path] = None, fps: int = 10) -> None:
    scenario = load_json(scenario_path)
    log = load_json(log_path)
    frames = log["frames"]
    if not frames:
        raise ValueError("log contains no frames")
    _ = np.array([frame["ego_speed"] for frame in frames])
    fig = plt.figure(figsize=(13, 7), facecolor="#FAFAFA")
    fig.suptitle(f"ReactiveAgents - {scenario.get('name', '')}", fontsize=12, fontweight="bold", color="#212121", y=0.98)
    ax = fig.add_axes([0.05, 0.12, 0.70, 0.80])
    ax.set_facecolor("#F5F5F5")
    ax.grid(True, alpha=0.3, color="#BDBDBD")
    ax.set_aspect("equal", adjustable="box")
    ax.set_xlabel("x [m]", fontsize=9)
    ax.set_ylabel("y [m]", fontsize=9)
    ax.set_xlim(*compute_axis_limits(scenario, log)[:2])
    y_min, y_max = compute_axis_limits(scenario, log)[2:]
    ax.set_ylim(y_min, y_max)
    draw_static_scene(ax, scenario)
    ax_time = fig.add_axes([0.05, 0.04, 0.70, 0.05])
    ax_time.set_xlim(0, log["duration"])
    ax_time.set_ylim(0, 1)
    ax_time.set_xlabel("time [s]", fontsize=8)
    ax_time.set_yticks([])
    ax_time.set_facecolor("#EEEEEE")
    time_bar = ax_time.axvline(x=0, color="#EF5350", linewidth=2)
    create_info_panel(fig, scenario, log.get("metrics", {}))
    ego_visual = EgoVehicle(ax)
    agent_visuals: Dict[int, AgentVisual] = {}
    time_text = ax.text(0.02, 0.97, "", transform=ax.transAxes, fontsize=9, va="top", color="#212121", bbox={"boxstyle": "round,pad=0.3", "facecolor": "white", "alpha": 0.8})

    def update(frame_idx: int) -> List[Any]:
        frame = frames[frame_idx]
        ego_visual.update(frame)
        for agent_data in frame["agents"]:
            agent_id = agent_data["id"]
            if agent_id not in agent_visuals:
                agent_visuals[agent_id] = AgentVisual(ax, agent_id, agent_data["type"])
            agent_visuals[agent_id].update(agent_data)
        time_text.set_text(f"t = {frame['time']:.1f}s")
        time_bar.set_xdata([frame["time"], frame["time"]])
        artists: List[Any] = [time_bar, time_text, ego_visual.rect, ego_visual.speed_label]
        for visual in agent_visuals.values():
            artists += [visual.circle, visual.intent_label, visual.speed_label, visual.trail_line]
        return artists

    anim = FuncAnimation(fig, update, frames=len(frames), interval=int(1000 / fps), blit=False, repeat=True)
    if output:
        anim.save(str(output), writer="ffmpeg", fps=fps, dpi=150, extra_args=["-vcodec", "libx264", "-pix_fmt", "yuv420p"])
    else:
        plt.show()


def preview_scenario(scenario_path: Path) -> None:
    scenario = load_json(scenario_path)
    fig, ax = plt.subplots(figsize=(9, 7))
    ax.set_title(f"Preview: {scenario.get('name', '')}")
    ax.set_aspect("equal")
    ax.grid(True, alpha=0.25)
    draw_static_scene(ax, scenario)
    ego = scenario["ego_initial_state"]
    ax.arrow(ego["pose"]["x"], ego["pose"]["y"], ego["velocity"]["vx"], ego["velocity"]["vy"], color="red", width=0.08, length_includes_head=True)
    for agent in scenario.get("agents", []):
        pose = agent["initial_pose"]
        color = "orange" if agent.get("type") == "cyclist" else "green"
        ax.scatter([pose["x"]], [pose["y"]], color=color, s=120, zorder=6)
    ax.set_xlabel("x [m]")
    ax.set_ylabel("y [m]")
    plt.tight_layout()
    plt.show()


def main() -> None:
    parser = argparse.ArgumentParser(description="ReactiveAgents scenario visualizer")
    parser.add_argument("scenario", type=Path, help="Scenario JSON file")
    parser.add_argument("--log", type=Path, default=None, help="Simulation log JSON. If omitted, shows static preview only.")
    parser.add_argument("--output", type=Path, default=None, help="Save animation to MP4 file instead of showing interactively.")
    parser.add_argument("--fps", type=int, default=10, help="Frames per second for animation")
    args = parser.parse_args()
    if args.log:
        animate_scenario(args.scenario, args.log, args.output, args.fps)
    else:
        print("No --log provided. Showing static scenario preview.")
        preview_scenario(args.scenario)


if __name__ == "__main__":
    main()
