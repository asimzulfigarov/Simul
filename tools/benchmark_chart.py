#!/usr/bin/env python3
"""
Generate a ReactiveAgents benchmark comparison chart.

Usage:
  python3 tools/benchmark_chart.py --binary bazel-bin/apps/benchmark_comparison \
      --output benchmark.png
"""

import argparse
import re
import subprocess
from pathlib import Path
from typing import Dict, List, Tuple

import matplotlib.pyplot as plt
import numpy as np


def parse_comparison_output(text: str) -> Dict[str, Dict[str, Tuple[float, float]]]:
    scenarios: Dict[str, Dict[str, Tuple[float, float]]] = {}
    current = ""
    for line in text.splitlines():
        if line.startswith("Scenario: "):
            current = line.split("Scenario: ", 1)[1].strip()
            scenarios[current] = {}
        elif current and line.startswith("Collisions"):
            values = re.findall(r"\d+", line)
            scenarios[current]["collisions"] = (float(values[0]), float(values[1]))
        elif current and line.startswith("Min Human Clearance"):
            values = re.findall(r"\d+\.\d+", line)
            scenarios[current]["clearance"] = (float(values[0]), float(values[1]))
    return scenarios


def run_binary(binary: Path) -> Dict[str, Dict[str, Tuple[float, float]]]:
    result = subprocess.run([str(binary)], check=True, capture_output=True, text=True)
    return parse_comparison_output(result.stdout)


def make_chart(data: Dict[str, Dict[str, Tuple[float, float]]], output: Path) -> None:
    scenarios: List[str] = list(data)
    labels = [name.replace("_", "\n") for name in scenarios]
    baseline_clearance = [data[name]["clearance"][0] for name in scenarios]
    reactive_clearance = [data[name]["clearance"][1] for name in scenarios]
    baseline_collisions = [data[name]["collisions"][0] for name in scenarios]
    reactive_collisions = [data[name]["collisions"][1] for name in scenarios]
    x = np.arange(len(scenarios))
    width = 0.36

    fig, axes = plt.subplots(1, 2, figsize=(14, 6))
    fig.suptitle("ReactiveAgents Performance Benchmark", fontsize=14, fontweight="bold")
    axes[0].bar(x - width / 2, baseline_clearance, width, label="Baseline", color="#E57373")
    axes[0].bar(x + width / 2, reactive_clearance, width, label="ReactiveAgents", color="#66BB6A")
    axes[0].axhline(0.5, color="#B71C1C", linestyle="--", linewidth=1)
    axes[0].set_title("Minimum Human Clearance: Baseline vs ReactiveAgents")
    axes[0].set_ylabel("clearance [m]")
    axes[0].set_xticks(x)
    axes[0].set_xticklabels(labels, rotation=35, ha="right", fontsize=8)
    axes[0].legend()

    axes[1].bar(x - width / 2, baseline_collisions, width, label="Baseline", color="#E57373")
    axes[1].bar(x + width / 2, reactive_collisions, width, label="ReactiveAgents", color="#66BB6A")
    axes[1].set_title("Collision Count: Baseline vs ReactiveAgents")
    axes[1].set_ylabel("collisions")
    axes[1].set_xticks(x)
    axes[1].set_xticklabels(labels, rotation=35, ha="right", fontsize=8)
    axes[1].legend()

    collisions_eliminated = int(sum(baseline_collisions) - sum(reactive_collisions))
    clearance_improvement = float(np.mean(np.array(reactive_clearance) - np.array(baseline_clearance)))
    fig.text(
        0.5,
        0.02,
        f"ReactiveAgents eliminates {collisions_eliminated} collisions and improves clearance by {clearance_improvement:.2f}m on average",
        ha="center",
        fontsize=10,
    )
    fig.tight_layout(rect=(0, 0.06, 1, 0.95))
    output.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(output, dpi=200)


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate benchmark comparison chart")
    parser.add_argument("--binary", type=Path, required=True, help="Path to benchmark_comparison binary")
    parser.add_argument("--output", type=Path, default=Path("benchmark.png"), help="Output PNG path")
    args = parser.parse_args()
    make_chart(run_binary(args.binary), args.output)


if __name__ == "__main__":
    main()
