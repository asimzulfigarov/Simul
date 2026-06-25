#include "reactive_agents/prediction/intent_aware_predictor.hpp"

#include "reactive_agents/prediction/constant_velocity.hpp"
#include "reactive_agents/prediction/social_force_predictor.hpp"
#include "reactive_agents/trajectory/validator.hpp"

namespace ra {

IntentAwarePredictor::IntentAwarePredictor(BehaviorConfig config) : config_(config) {}

AgentTrajectory IntentAwarePredictor::predict(const AgentState& agent, const EgoState& ego, const SceneContext& scene,
                                              double horizon_seconds, double dt) const {
  SocialForcePredictor reactive(config_);
  ConstantVelocityPredictor baseline;
  AgentTrajectory main = reactive.predict(agent, ego, scene, horizon_seconds, dt);
  const AgentTrajectory cv = baseline.predict(agent, ego, scene, horizon_seconds, dt);

  const std::size_t count = std::min(main.states.size(), cv.states.size());
  for (std::size_t i = 0; i < count; ++i) {
    main.states[i].pose.x = main.states[i].pose.x * 0.7 + cv.states[i].pose.x * 0.3;
    main.states[i].pose.y = main.states[i].pose.y * 0.7 + cv.states[i].pose.y * 0.3;
    main.states[i].confidence = 0.9 - 0.25 * (static_cast<double>(i) / std::max<std::size_t>(1, count));
  }
  TrajectoryValidator validator;
  main.risk_score = validator.assess(main, ego, dt).collision_probability;
  return main;
}

}  // namespace ra
