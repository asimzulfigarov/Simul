#include "reactive_agents/prediction/social_force_predictor.hpp"

#include "reactive_agents/behavior/cyclist_behavior.hpp"
#include "reactive_agents/behavior/pedestrian_behavior.hpp"

namespace ra {

SocialForcePredictor::SocialForcePredictor(BehaviorConfig config) : config_(config) {}

AgentTrajectory SocialForcePredictor::predict(const AgentState& agent, const EgoState& ego, const SceneContext& scene,
                                              double horizon_seconds, double dt) const {
  AgentTrajectory trajectory;
  trajectory.agent_id = agent.id;
  trajectory.agent_type = agent.type;
  trajectory.duration = horizon_seconds;

  AgentState rollout = agent;
  PedestrianBehavior pedestrian(config_);
  CyclistBehavior cyclist(config_);
  for (double t = 0.0; t <= horizon_seconds + 1e-9; t += dt) {
    trajectory.states.push_back({rollout.pose, rollout.velocity, t, rollout.current_intent, 0.85});
    rollout = agent.type == AgentType::kCyclist ? cyclist.update(rollout, ego, scene, dt)
                                                : pedestrian.update(rollout, ego, scene, dt);
  }
  trajectory.dominant_intent = trajectory.states.empty() ? AgentIntent::kUnknown : trajectory.states.back().intent;
  return trajectory;
}

}  // namespace ra
