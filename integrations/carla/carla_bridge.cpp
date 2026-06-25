#include "carla_bridge.hpp"

namespace ra {
namespace carla {

Pose2D carlaToRaPose(const CarlaPose2D& pose) {
  return {pose.x, -pose.y, -pose.yaw_degrees * kPi / 180.0};
}

CarlaPose2D raToCarlaPose(const Pose2D& pose) {
  return {pose.x, -pose.y, -pose.yaw * 180.0 / kPi};
}

}  // namespace carla
}  // namespace ra
