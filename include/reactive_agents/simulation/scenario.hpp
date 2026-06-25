#pragma once

#include <string>
#include <vector>

#include "reactive_agents/core/agent_state.hpp"
#include "reactive_agents/core/ego_state.hpp"
#include "reactive_agents/core/scene_context.hpp"

namespace ra {

struct Scenario {
  std::string name;
  std::string description;
  double duration_seconds{15.0};
  double time_step{0.1};
  EgoState ego_initial_state;
  std::string ego_behavior{"constant_velocity"};
  SceneContext scene;
  std::vector<AgentState> agents;
  bool require_no_collision{true};
  double min_clearance_meters{0.5};
  bool require_pedestrian_crosses{false};
  double max_hesitation_time{-1.0};
};

class ScenarioLoader {
 public:
  [[nodiscard]] static Scenario loadFromJsonFile(const std::string& path);
};

}  // namespace ra
