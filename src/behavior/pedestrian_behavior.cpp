#include "reactive_agents/behavior/pedestrian_behavior.hpp"

#include <algorithm>

namespace ra {

PedestrianBehavior::PedestrianBehavior(BehaviorConfig config)
    : config_(config), intent_model_(config), force_model_(config) {}

AgentState PedestrianBehavior::update(const AgentState& state, const EgoState& ego, const SceneContext& scene, double dt) {
  AgentState next = state;
  if (!config_.use_reactive_behavior) {
    Vector2 velocity = next.velocity.toVector();
    if (velocity.norm() < 1e-4) {
      const Vector2 to_goal{next.goal.x - next.pose.x, next.goal.y - next.pose.y};
      velocity = to_goal.normalized() * next.preferred_speed;
    }
    next.pose.x += velocity.x * dt;
    next.pose.y += velocity.y * dt;
    if (velocity.norm() > 1e-4) {
      next.pose.yaw = std::atan2(velocity.y, velocity.x);
    }
    next.velocity = {velocity.x, velocity.y};
    next.hesitation = 0.0;
    next.current_intent = AgentIntent::kContinuing;
    next.timestamp += dt;
    next.history.push_back({next.pose, next.velocity, next.timestamp, next.current_intent, 1.0});
    return next;
  }

  next.current_intent = intent_model_.classify(state, ego, scene);

  if (next.current_intent == AgentIntent::kWaiting || next.current_intent == AgentIntent::kYielding) {
    next.hesitation = clamp(next.hesitation + dt * 1.8, 0.0, 1.0);
  } else {
    next.hesitation = clamp(next.hesitation - dt * 1.2, 0.0, 1.0);
  }

  for (const auto& crosswalk : scene.crosswalks) {
    if (next.pose.position().distanceTo(crosswalk.center) < config_.crossing_commitment_distance) {
      next.committed_to_crossing = true;
    }
  }

  Vector2 force = force_model_.totalForce(next, ego, scene);
  if (next.current_intent == AgentIntent::kWaiting) {
    force = force - next.velocity.toVector() * 4.0;
  }
  if (next.current_intent == AgentIntent::kYielding && scene.context == CrossingContext::kNarrowCorridor) {
    force = force + Vector2{0.0, (next.pose.y >= ego.pose.y ? 1.0 : -1.0) * config_.max_acceleration};
  }

  Vector2 velocity = next.velocity.toVector() + force * dt;
  const double max_speed = next.current_intent == AgentIntent::kWaiting ? 0.15 : std::max(0.1, next.max_speed);
  if (velocity.norm() > max_speed) {
    velocity = velocity.normalized() * max_speed;
  }

  next.pose.x += velocity.x * dt;
  next.pose.y += velocity.y * dt;
  if (velocity.norm() > 1e-4) {
    next.pose.yaw = std::atan2(velocity.y, velocity.x);
  }
  next.velocity = {velocity.x, velocity.y};
  next.timestamp += dt;
  next.history.push_back({next.pose, next.velocity, next.timestamp, next.current_intent, 1.0 - next.hesitation * 0.25});
  return next;
}

}  // namespace ra
