#pragma once

#include "reactive_agents/core/agent_state.hpp"
#include "reactive_agents/core/ego_state.hpp"

namespace ra {

class TrajectoryValidator {
 public:
  [[nodiscard]] RiskAssessment assess(const AgentTrajectory& trajectory, const EgoState& ego, double dt) const;
};

}  // namespace ra
