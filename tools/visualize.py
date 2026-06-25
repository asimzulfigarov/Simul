#!/usr/bin/env python3
"""2D ReactiveAgents scenario visualizer."""

import argparse
import json
from pathlib import Path

import matplotlib.pyplot as plt


def load(path: Path):
    with path.open("r", encoding="utf-8") as handle:
        return json.load(handle)


def draw_scenario(data):
    fig, ax = plt.subplots(figsize=(8, 6))
    ax.set_title(data.get("name", "ReactiveAgents scenario"))
    ax.set_aspect("equal", adjustable="box")
    ax.grid(True, alpha=0.25)

    for crosswalk in data.get("scene", {}).get("crosswalks", []):
        center = crosswalk["center"]
        rect = plt.Rectangle(
            (center["x"] - crosswalk["width"] / 2, center["y"] - crosswalk["length"] / 2),
            crosswalk["width"],
            crosswalk["length"],
            fill=False,
            linestyle="--",
            edgecolor="goldenrod",
            linewidth=2,
        )
        ax.add_patch(rect)

    ego = data["ego_initial_state"]
    ax.arrow(
        ego["pose"]["x"],
        ego["pose"]["y"],
        ego["velocity"]["vx"],
        ego["velocity"]["vy"],
        color="red",
        width=0.05,
        length_includes_head=True,
    )

    for agent in data.get("agents", []):
        pose = agent["initial_pose"]
        color = "orange" if agent.get("type") == "cyclist" else "green"
        ax.scatter([pose["x"]], [pose["y"]], color=color, s=90)
        goal = agent.get("goal")
        if goal:
            ax.plot([pose["x"], goal["x"]], [pose["y"], goal["y"]], color=color, alpha=0.35)
            ax.scatter([goal["x"]], [goal["y"]], color=color, marker="x")

    ax.set_xlabel("x [m]")
    ax.set_ylabel("y [m]")
    return fig


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("scenario", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    fig = draw_scenario(load(args.scenario))
    if args.output:
        fig.savefig(args.output, dpi=160)
    else:
        plt.show()


if __name__ == "__main__":
    main()
