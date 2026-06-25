#pragma once

#include "reactive_agents/reactive_agents.hpp"

namespace ra {
namespace carla {

struct CarlaPose2D {
  double x{0.0};
  double y{0.0};
  double yaw_degrees{0.0};
};

[[nodiscard]] Pose2D carlaToRaPose(const CarlaPose2D& pose);
[[nodiscard]] CarlaPose2D raToCarlaPose(const Pose2D& pose);

}  // namespace carla
}  // namespace ra
