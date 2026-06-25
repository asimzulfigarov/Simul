#pragma once

#include "reactive_agents/behavior/behavior_engine.hpp"
#include "reactive_agents/prediction/predictor.hpp"

namespace ra {

class IntentAwarePredictor final : public Predictor {
 public:
  explicit IntentAwarePredictor(BehaviorConfig config = {});
  AgentTrajectory predict(const AgentState& agent, const EgoState& ego, const SceneContext& scene,
                          double horizon_seconds, double dt) const override;

 private:
  BehaviorConfig config_;
};

}  // namespace ra
