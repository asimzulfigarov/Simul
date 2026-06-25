# Integration Guide

Include `reactive_agents/reactive_agents.hpp`, create an `AgentRegistry`, register pedestrians and cyclists, and call `updateAll` once per simulator tick with the current `EgoState` and `SceneContext`.

The returned map contains updated positions, velocities, intent labels, hesitation state, and history.
