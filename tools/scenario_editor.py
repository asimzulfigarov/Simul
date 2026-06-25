#!/usr/bin/env python3
"""Minimal scenario creation helper."""

import json
from pathlib import Path


def write_empty(path: Path):
    scenario = {
        "name": path.stem,
        "description": "",
        "duration_seconds": 10.0,
        "time_step": 0.1,
        "ego_initial_state": {"pose": {"x": 0, "y": 0, "yaw": 0}, "velocity": {"vx": 0, "vy": 0}},
        "ego_behavior": {"type": "constant_velocity"},
        "scene": {"crosswalks": [], "corridors": [], "static_obstacles": []},
        "agents": [],
        "success_criteria": {"no_collision": True, "min_clearance_meters": 0.5},
    }
    path.write_text(json.dumps(scenario, indent=2), encoding="utf-8")


if __name__ == "__main__":
    write_empty(Path("new_scenario.json"))
