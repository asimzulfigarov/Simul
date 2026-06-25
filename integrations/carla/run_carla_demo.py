#!/usr/bin/env python3
"""
Run ReactiveAgents crosswalk demo inside CARLA.

Requires CARLA 0.9.15 server on localhost:2000 and installed reactive_agents
Python bindings.
"""

import argparse
import time
from pathlib import Path
from typing import Any

from carla_bridge import CarlaBridge


def run_demo(scenario: Path, town: str, duration: float) -> None:
    import carla

    client = carla.Client("localhost", 2000)
    client.set_timeout(10.0)
    world = client.load_world(town)
    bridge = CarlaBridge(world, str(scenario))
    bridge.setup()
    try:
        start = time.time()
        while time.time() - start < duration:
            world.tick()
            states: Any = bridge.tick(0.05)
        print(f"ReactiveAgents CARLA demo complete: {len(states)} controlled agents")
    finally:
        bridge.teardown()


def main() -> None:
    parser = argparse.ArgumentParser(description="Run ReactiveAgents crosswalk demo inside CARLA")
    parser.add_argument("--scenario", type=Path, default=Path("scenarios/crosswalk_yield.json"))
    parser.add_argument("--map", type=str, default="Town03")
    parser.add_argument("--duration", type=float, default=30.0)
    args = parser.parse_args()
    run_demo(args.scenario, args.map, args.duration)


if __name__ == "__main__":
    main()
