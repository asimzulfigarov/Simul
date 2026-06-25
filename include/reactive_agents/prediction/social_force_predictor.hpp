#pragma once

#include "reactive_agents/behavior/behavior_engine.hpp"
#include "reactive_agents/prediction/predictor.hpp"

namespace ra {

class SocialForcePredictor final : public Predictor {
 public:
  explicit SocialForcePredictor(BehaviorConfig config = {});
  AgentTrajectory predict(const AgentState& agent, const EgoState& ego, const SceneContext& scene,
                          double horizon_seconds, double dt) const override;

 private:
  BehaviorConfig config_;
};

}  // namespace ra
