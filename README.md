# ReactiveAgents SDK

ReactiveAgents is a C++20 behavior engine for reactive pedestrian and cyclist simulation. It provides ego-aware human behavior, intent labels, risk scores, deterministic scenario simulation, JSON scenario loading, Python-facing helper files, and demo tooling.

This repository implements the 0.1.0 demo release described in `reactive_agents_sdk_spec.md`.

## Build

```powershell
bazel test //...
```

## Quick Use

```cpp
#include "reactive_agents/reactive_agents.hpp"

ra::AgentRegistry registry;
ra::AgentState pedestrian;
pedestrian.type = ra::AgentType::kPedestrian;
pedestrian.pose = {0.0, -4.0, 1.5708};
pedestrian.velocity = {0.0, 1.2};
pedestrian.goal = {0.0, 4.0};

auto id = registry.addAgent(ra::AgentType::kPedestrian, pedestrian);
auto states = registry.updateAll(ego, scene, 0.1);
```
