#pragma once

#include "reactive_agents/core/agent_state.hpp"
#include "reactive_agents/core/ego_state.hpp"
#include "reactive_agents/core/scene_context.hpp"

namespace ra {

struct BehaviorConfig {
  bool use_reactive_behavior{true};
  double preferred_speed{1.2};
  double max_speed{2.0};
  double cyclist_preferred_speed{4.0};
  double cyclist_max_speed{6.0};
  double social_force_strength{2.0};
  double social_force_range{3.0};
  double ego_force_strength{3.0};
  double ego_force_range{5.0};
  double hesitation_distance{4.0};
  double crossing_commitment_distance{1.5};
  double yielding_speed_threshold{0.7};
  double approach_speed_threshold{3.0};
  double overtake_swerve_threshold{1.5};
  double max_lateral_swerve{0.8};
  double max_acceleration{3.0};
};

class IAgent {
 public:
  virtual ~IAgent() = default;
  virtual AgentState update(const AgentState& state, const EgoState& ego, const SceneContext& scene, double dt) = 0;
};

}  // namespace ra
