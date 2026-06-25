#!/usr/bin/env python3
"""Smoke tests for the ReactiveAgents visualizer helpers."""

import importlib.util
import json
import math
import unittest
from pathlib import Path


HAS_DEPS = importlib.util.find_spec("matplotlib") is not None and importlib.util.find_spec("numpy") is not None


@unittest.skipUnless(HAS_DEPS, "matplotlib and numpy are optional demo dependencies")
class VisualizerTest(unittest.TestCase):
    def setUp(self) -> None:
        import matplotlib

        matplotlib.use("Agg")
        import visualize

        self.visualize = visualize
        self.scenario_paths = sorted(Path("scenarios").glob("*.json"))

    def test_load_json_works_on_scenarios(self) -> None:
        self.assertTrue(self.scenario_paths)
        for path in self.scenario_paths:
            self.assertIn("name", self.visualize.load_json(path))

    def test_compute_axis_limits_returns_finite_bounds(self) -> None:
        scenario = self.visualize.load_json(Path("scenarios/crosswalk_yield.json"))
        log = {
            "frames": [
                {
                    "ego_x": -1.0,
                    "ego_y": 0.0,
                    "agents": [{"x": 0.0, "y": 1.0}],
                }
            ]
        }
        bounds = self.visualize.compute_axis_limits(scenario, log)
        self.assertEqual(len(bounds), 4)
        self.assertTrue(all(math.isfinite(value) for value in bounds))

    def test_preview_scenario_runs(self) -> None:
        self.visualize.preview_scenario(Path("scenarios/crosswalk_yield.json"))


if __name__ == "__main__":
    unittest.main()
