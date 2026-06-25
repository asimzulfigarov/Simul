from pathlib import Path


def scenario_path(name: str) -> Path:
    return Path(__file__).resolve().parents[3] / "scenarios" / f"{name}.json"
