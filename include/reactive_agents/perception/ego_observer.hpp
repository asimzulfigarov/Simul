#pragma once

#include "reactive_agents/core/agent_state.hpp"
#include "reactive_agents/core/ego_state.hpp"

namespace ra {

class EgoObserver {
 public:
  [[nodiscard]] static double approachSpeed(const EgoState& ego, const AgentState& agent);
  [[nodiscard]] static bool isApproaching(const EgoState& ego, const AgentState& agent, double min_speed = 0.5);
};

}  // namespace ra
