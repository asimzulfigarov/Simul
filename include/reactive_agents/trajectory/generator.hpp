#pragma once

#include "reactive_agents/core/agent_state.hpp"

namespace ra {

class TrajectoryGenerator {
 public:
  [[nodiscard]] AgentTrajectory generateConstantVelocity(const AgentState& agent, double horizon_seconds, double dt) const;
};

}  // namespace ra
