#pragma once

#include <cstdint>
#include <vector>

#include "reactive_agents/core/types.hpp"

namespace ra {

struct AgentState {
  std::uint64_t id{0};
  AgentType type{AgentType::kPedestrian};
  Pose2D pose;
  Velocity2D velocity;
  double timestamp{0.0};
  double preferred_speed{1.2};
  double max_speed{2.0};
  double radius{0.3};
  double comfort_distance{2.0};
  Position2D goal{0.0, 0.0};
  AgentIntent current_intent{AgentIntent::kUnknown};
  double hesitation{0.0};
  bool committed_to_crossing{false};
  std::vector<TrajectoryState> history;
};

}  // namespace ra
