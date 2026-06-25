#include "reactive_agents/perception/ego_observer.hpp"

namespace ra {

double EgoObserver::approachSpeed(const EgoState& ego, const AgentState& agent) {
  const Vector2 to_agent{agent.pose.x - ego.pose.x, agent.pose.y - ego.pose.y};
  const double distance = to_agent.norm();
  if (distance < 1e-6) {
    return ego.speed();
  }
  return ego.velocity.toVector().dot(to_agent / distance);
}

bool EgoObserver::isApproaching(const EgoState& ego, const AgentState& agent, double min_speed) {
  return approachSpeed(ego, agent) > min_speed;
}

}  // namespace ra
