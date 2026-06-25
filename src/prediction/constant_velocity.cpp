#include "reactive_agents/prediction/constant_velocity.hpp"

namespace ra {

AgentTrajectory ConstantVelocityPredictor::predict(const AgentState& agent, const EgoState&, const SceneContext&,
                                                   double horizon_seconds, double dt) const {
  AgentTrajectory trajectory;
  trajectory.agent_id = agent.id;
  trajectory.agent_type = agent.type;
  trajectory.duration = horizon_seconds;
  trajectory.dominant_intent = agent.current_intent;
  for (double t = 0.0; t <= horizon_seconds + 1e-9; t += dt) {
    Pose2D pose{agent.pose.x + agent.velocity.vx * t, agent.pose.y + agent.velocity.vy * t, agent.pose.yaw};
    trajectory.states.push_back({pose, agent.velocity, t, agent.current_intent, 0.8});
  }
  return trajectory;
}

}  // namespace ra
