#include "reactive_agents/behavior/cyclist_behavior.hpp"

namespace ra {

CyclistBehavior::CyclistBehavior(BehaviorConfig config)
    : config_(config), intent_model_(config), force_model_(config) {}

AgentState CyclistBehavior::update(const AgentState& state, const EgoState& ego, const SceneContext& scene, double dt) {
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

  Vector2 force = force_model_.desiredForce(next) + force_model_.obstacleRepulsion(next, scene);
  const double lateral_clearance = std::abs(next.pose.y - ego.pose.y);
  const bool ego_overtaking = ego.pose.x < next.pose.x && ego.velocity.vx > next.velocity.vx;
  if (ego_overtaking && lateral_clearance < config_.overtake_swerve_threshold) {
    next.current_intent = AgentIntent::kEvading;
    const double direction = next.pose.y >= ego.pose.y ? 1.0 : -1.0;
    force = force + Vector2{0.0, direction * config_.max_lateral_swerve / std::max(dt, 0.05)};
  } else if (ego_overtaking) {
    force = force + Vector2{0.4, 0.0};
  }

  Vector2 velocity = next.velocity.toVector() + force * dt;
  if (velocity.norm() > next.max_speed) {
    velocity = velocity.normalized() * next.max_speed;
  }

  next.pose.x += velocity.x * dt;
  next.pose.y += velocity.y * dt;
  if (velocity.norm() > 1e-4) {
    next.pose.yaw = std::atan2(velocity.y, velocity.x);
  }
  next.velocity = {velocity.x, velocity.y};
  next.timestamp += dt;
  next.history.push_back({next.pose, next.velocity, next.timestamp, next.current_intent, 0.9});
  return next;
}

}  // namespace ra
