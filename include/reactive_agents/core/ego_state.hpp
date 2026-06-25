#pragma once

#include "reactive_agents/core/types.hpp"

namespace ra {

struct EgoState {
  Pose2D pose;
  Velocity2D velocity;
  double acceleration{0.0};
  double yaw_rate{0.0};
  double timestamp{0.0};

  [[nodiscard]] double speed() const { return velocity.speed(); }
  [[nodiscard]] bool isDecelerating() const { return acceleration < -0.1; }
  [[nodiscard]] bool isYielding() const { return speed() < 0.7 || acceleration < -1.0; }
};

}  // namespace ra
