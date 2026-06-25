#pragma once

#include "reactive_agents/behavior/intent_model.hpp"
#include "reactive_agents/behavior/social_force_model.hpp"

namespace ra {

class PedestrianBehavior final : public IAgent {
 public:
  explicit PedestrianBehavior(BehaviorConfig config = {});
  AgentState update(const AgentState& state, const EgoState& ego, const SceneContext& scene, double dt) override;

 private:
  BehaviorConfig config_;
  IntentModel intent_model_;
  SocialForceModel force_model_;
};

}  // namespace ra
