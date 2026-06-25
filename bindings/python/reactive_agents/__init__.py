"""Python package shim for ReactiveAgents pybind11 builds."""

try:
    from .reactive_agents import *  # type: ignore  # noqa: F401,F403
except ImportError:
    pass
