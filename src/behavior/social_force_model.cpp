#include "reactive_agents/behavior/social_force_model.hpp"

#include <cmath>

namespace ra {

SocialForceModel::SocialForceModel(BehaviorConfig config) : config_(config) {}

Vector2 SocialForceModel::desiredForce(const AgentState& agent) const {
  const Vector2 to_goal{agent.goal.x - agent.pose.x, agent.goal.y - agent.pose.y};
  const Vector2 desired_velocity = to_goal.normalized() * agent.preferred_speed;
  return (desired_velocity - agent.velocity.toVector()) / 0.5;
}

Vector2 SocialForceModel::egoRepulsion(const AgentState& agent, const EgoState& ego) const {
  const Vector2 away{agent.pose.x - ego.pose.x, agent.pose.y - ego.pose.y};
  const double distance = std::max(away.norm(), 1e-3);
  if (distance > config_.ego_force_range) {
    return {};
  }
  const double magnitude = config_.ego_force_strength * std::exp(-distance / std::max(0.1, config_.ego_force_range));
  return away.normalized() * magnitude;
}

Vector2 SocialForceModel::obstacleRepulsion(const AgentState& agent, const SceneContext& scene) const {
  Vector2 force;
  for (const auto& obstacle : scene.static_obstacles) {
    const Vector2 away{agent.pose.x - obstacle.center.x, agent.pose.y - obstacle.center.y};
    const double distance = std::max(away.norm() - obstacle.radius - agent.radius, 1e-3);
    if (distance < config_.social_force_range) {
      force = force + away.normalized() * (config_.social_force_strength * std::exp(-distance / config_.social_force_range));
    }
  }
  return force;
}

Vector2 SocialForceModel::totalForce(const AgentState& agent, const EgoState& ego, const SceneContext& scene) const {
  Vector2 force = desiredForce(agent) + egoRepulsion(agent, ego) + obstacleRepulsion(agent, scene);
  const double norm = force.norm();
  if (norm > config_.max_acceleration) {
    force = force.normalized() * config_.max_acceleration;
  }
  return force;
}

}  // namespace ra
