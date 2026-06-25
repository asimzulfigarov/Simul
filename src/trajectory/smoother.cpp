#include "reactive_agents/trajectory/smoother.hpp"

namespace ra {

AgentTrajectory TrajectorySmoother::smooth(const AgentTrajectory& trajectory, double alpha) const {
  AgentTrajectory out = trajectory;
  if (out.states.size() < 3) {
    return out;
  }
  for (std::size_t i = 1; i + 1 < trajectory.states.size(); ++i) {
    out.states[i].pose.x = trajectory.states[i].pose.x * (1.0 - alpha) +
                           (trajectory.states[i - 1].pose.x + trajectory.states[i + 1].pose.x) * 0.5 * alpha;
    out.states[i].pose.y = trajectory.states[i].pose.y * (1.0 - alpha) +
                           (trajectory.states[i - 1].pose.y + trajectory.states[i + 1].pose.y) * 0.5 * alpha;
  }
  return out;
}

}  // namespace ra
