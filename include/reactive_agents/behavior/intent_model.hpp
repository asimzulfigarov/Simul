#pragma once

#include "reactive_agents/behavior/behavior_engine.hpp"

namespace ra {

class IntentModel {
 public:
  explicit IntentModel(BehaviorConfig config = {});
  [[nodiscard]] AgentIntent classify(const AgentState& agent, const EgoState& ego, const SceneContext& scene) const;

 private:
  BehaviorConfig config_;
};

}  // namespace ra
