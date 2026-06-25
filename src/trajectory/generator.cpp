#include "reactive_agents/trajectory/generator.hpp"

namespace ra {

AgentTrajectory TrajectoryGenerator::generateConstantVelocity(const AgentState& agent, double horizon_seconds, double dt) const {
  AgentTrajectory trajectory;
  trajectory.agent_id = agent.id;
  trajectory.agent_type = agent.type;
  trajectory.duration = horizon_seconds;
  trajectory.dominant_intent = agent.current_intent;
  for (double t = 0.0; t <= horizon_seconds + 1e-9; t += dt) {
    trajectory.states.push_back({{agent.pose.x + agent.velocity.vx * t, agent.pose.y + agent.velocity.vy * t, agent.pose.yaw},
                                 agent.velocity, t, agent.current_intent, 1.0});
  }
  return trajectory;
}

}  // namespace ra
