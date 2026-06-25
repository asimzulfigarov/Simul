#pragma once

#include "reactive_agents/prediction/predictor.hpp"

namespace ra {

class ConstantVelocityPredictor final : public Predictor {
 public:
  AgentTrajectory predict(const AgentState& agent, const EgoState& ego, const SceneContext& scene,
                          double horizon_seconds, double dt) const override;
};

}  // namespace ra
