#include "reactive_agents/trajectory/validator.hpp"

namespace ra {

RiskAssessment TrajectoryValidator::assess(const AgentTrajectory& trajectory, const EgoState& ego, double dt) const {
  RiskAssessment risk;
  risk.predicted_intent = trajectory.dominant_intent;
  for (const auto& state : trajectory.states) {
    const double t = state.time_from_start;
    const Position2D ego_pos{ego.pose.x + ego.velocity.vx * t, ego.pose.y + ego.velocity.vy * t};
    const double clearance = state.pose.position().distanceTo(ego_pos);
    if (clearance < risk.minimum_clearance) {
      risk.minimum_clearance = clearance;
      risk.time_to_conflict = t;
    }
  }
  if (risk.minimum_clearance > 3.0) {
    risk.collision_probability = 0.0;
    risk.time_to_conflict = std::numeric_limits<double>::infinity();
  } else {
    risk.collision_probability = clamp((3.0 - risk.minimum_clearance) / 3.0, 0.0, 1.0);
    if (risk.minimum_clearance > 0.5) {
      risk.time_to_conflict += dt;
    }
  }
  return risk;
}

}  // namespace ra
