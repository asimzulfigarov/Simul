#include "reactive_agents/behavior/intent_model.hpp"

namespace ra {

namespace {
double distanceToEgo(const AgentState& agent, const EgoState& ego) {
  return agent.pose.position().distanceTo(ego.pose.position());
}

bool egoApproachingAgent(const AgentState& agent, const EgoState& ego) {
  const Vector2 to_agent{agent.pose.x - ego.pose.x, agent.pose.y - ego.pose.y};
  const double dist = to_agent.norm();
  if (dist < 1e-6) {
    return true;
  }
  return ego.velocity.toVector().dot(to_agent / dist) > 0.5;
}

bool nearCrosswalk(const AgentState& agent, const SceneContext& scene) {
  for (const auto& crosswalk : scene.crosswalks) {
    if (agent.pose.position().distanceTo(crosswalk.center) <= std::max(crosswalk.width, crosswalk.length)) {
      return true;
    }
  }
  return scene.context == CrossingContext::kMarkedCrosswalk || scene.context == CrossingContext::kIntersection;
}
}  // namespace

IntentModel::IntentModel(BehaviorConfig config) : config_(config) {}

AgentIntent IntentModel::classify(const AgentState& agent, const EgoState& ego, const SceneContext& scene) const {
  const double ego_distance = distanceToEgo(agent, ego);
  const bool approaching = egoApproachingAgent(agent, ego) && ego.speed() >= config_.approach_speed_threshold;

  if (agent.velocity.speed() < 0.05 && agent.hesitation > 0.7) {
    return AgentIntent::kStopped;
  }
  if (agent.type == AgentType::kCyclist && ego_distance < config_.ego_force_range &&
      ego_distance > config_.overtake_swerve_threshold && ego.speed() > agent.velocity.speed()) {
    return AgentIntent::kEvading;
  }
  if (nearCrosswalk(agent, scene)) {
    if (agent.committed_to_crossing || ego.isYielding() || ego.speed() < config_.yielding_speed_threshold) {
      return AgentIntent::kCrossing;
    }
    if (approaching && ego_distance < config_.ego_force_range + config_.hesitation_distance) {
      return AgentIntent::kWaiting;
    }
    return AgentIntent::kCrossing;
  }
  if (scene.context == CrossingContext::kNarrowCorridor && approaching && ego_distance < config_.ego_force_range) {
    return AgentIntent::kYielding;
  }
  if (ego_distance < 1.2 && ego.speed() > 1.0) {
    return AgentIntent::kEvading;
  }
  return AgentIntent::kContinuing;
}

}  // namespace ra
