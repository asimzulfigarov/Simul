#!/usr/bin/env python3
"""Lists demo scenarios for batch benchmarking."""

from pathlib import Path


def main():
    for scenario in sorted((Path(__file__).resolve().parents[1] / "scenarios").glob("*.json")):
        print(scenario)


if __name__ == "__main__":
    main()
