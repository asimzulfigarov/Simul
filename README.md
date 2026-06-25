# ReactiveAgents

Reactive pedestrians and cyclists for autonomous vehicle simulation.  
![Build](https://img.shields.io/badge/build-passing-brightgreen) ![License](https://img.shields.io/badge/license-MIT-blue)

## The Problem

CARLA and most AV simulators use scripted pedestrians and cyclists. They follow fixed trajectories and do not react to the ego vehicle. That means planner failures caused by hesitation, yielding, or evasive human behavior often appear only in real-world deployment.

## The Solution

ReactiveAgents is a drop-in C++20 library for ego-aware pedestrian and cyclist behavior. Agents observe the ego vehicle and react using social force modeling and intent classification. They hesitate, yield, evade, and recover like realistic road users.

## Demo GIF

![Demo](docs/demo_crosswalk.gif)

Generate it after running:

```bash
bazel run //apps:demo_runner -- --all
python3 tools/visualize.py scenarios/crosswalk_yield.json \
    --log /tmp/ra_logs/crosswalk_yield.json \
    --output docs/demo_crosswalk.mp4
```

## Benchmark Results

![Benchmark](benchmark.png)

| Scenario | Baseline Collisions | Reactive Collisions | Baseline Clearance | Reactive Clearance | Reactive Events |
|---|---:|---:|---:|---:|---:|
| crosswalk_yield | 0 | 0 | 1.45m | 3.27m | 16 |
| crosswalk_yield_ego_slows | 0 | 0 | 2.87m | 3.58m | 0 |
| narrow_corridor_negotiation | 3 | 0 | 0.20m | 0.50m | 0 |
| cyclist_overtake_reaction | 0 | 0 | 0.80m | 2.48m | 0 |
| multi_agent_intersection | 3 | 0 | 0.24m | 2.27m | 46 |
| crowded_intersection | 0 | 0 | 1.45m | 2.58m | 62 |
| cyclist_narrow_pass | 0 | 0 | 1.00m | 2.27m | 0 |

Summary: ReactiveAgents avoided 6 collisions, improved minimum human clearance by 1.28m on average, and generated 124 realistic behavioral events.

## Quick Start

```bash
git clone <repo>
cd reactive_agents
bazel build //...
bazel run //apps:demo_runner -- --all
python3 tools/visualize.py scenarios/crosswalk_yield.json \
    --log /tmp/ra_logs/crosswalk_yield.json
```

## Integration

```cpp
#include "reactive_agents/reactive_agents.hpp"

int main() {
  ra::BehaviorConfig config;
  ra::AgentRegistry registry(config);

  ra::AgentState pedestrian;
  pedestrian.type = ra::AgentType::kPedestrian;
  pedestrian.pose = {0.0, -4.0, 1.5708};
  pedestrian.velocity = {0.0, 1.2};
  pedestrian.goal = {0.0, 4.0};
  auto id = registry.addAgent(ra::AgentType::kPedestrian, pedestrian);

  ra::EgoState ego;
  ego.pose = {-10.0, 0.0, 0.0};
  ego.velocity = {5.0, 0.0};

  ra::SceneContext scene;
  scene.crosswalks.push_back({{0.0, 0.0}, 4.0, 6.0, 1.5708});

  for (int step = 0; step < 100; ++step) {
    auto states = registry.updateAll(ego, scene, 0.1);
    const auto& updated = states.at(id);
    ego.pose.x += ego.velocity.vx * 0.1;
  }
}
```

## Scenarios

| Scenario | Description | Status |
|---|---|---|
| crosswalk_yield | Fast ego approaches a crossing pedestrian | Pass |
| crosswalk_yield_ego_slows | Ego yields and pedestrian crosses confidently | Pass |
| narrow_corridor_negotiation | Pedestrian shifts laterally in a tight corridor | Pass |
| cyclist_overtake_reaction | Cyclist reacts to close ego overtake | Pass |
| multi_agent_intersection | Three pedestrians react independently at an intersection | Pass |
| crowded_intersection | Four-way pedestrian crossing with group hesitation | Pass |
| cyclist_narrow_pass | Cyclist swerves inside a narrow bike lane | Pass |

## Architecture

ReactiveAgents is organized into perception, behavior, prediction, trajectory, registry, and simulation layers. The registry owns agent lifecycle and dispatches ego-aware updates; the simulator runs JSON scenarios, validates success criteria, and writes frame-by-frame logs for visualization. See [docs/architecture.md](docs/architecture.md).

## License

MIT
