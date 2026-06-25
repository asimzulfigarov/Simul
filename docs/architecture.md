# Architecture

ReactiveAgents is organized into perception, behavior, prediction, trajectory, registry, and simulation layers.

The behavior layer observes ego state and scene context, classifies intent, applies social-force dynamics, and updates agent state. The registry owns agent lifecycles and exposes batch update, prediction, and risk assessment APIs.
