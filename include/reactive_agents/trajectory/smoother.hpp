#pragma once

#include "reactive_agents/core/types.hpp"

namespace ra {

class TrajectorySmoother {
 public:
  [[nodiscard]] AgentTrajectory smooth(const AgentTrajectory& trajectory, double alpha = 0.35) const;
};

}  // namespace ra
