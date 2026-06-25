#pragma once

#include "reactive_agents/behavior/behavior_engine.hpp"

namespace ra {

class SocialForceModel {
 public:
  explicit SocialForceModel(BehaviorConfig config = {});
  [[nodiscard]] Vector2 desiredForce(const AgentState& agent) const;
  [[nodiscard]] Vector2 egoRepulsion(const AgentState& agent, const EgoState& ego) const;
  [[nodiscard]] Vector2 obstacleRepulsion(const AgentState& agent, const SceneContext& scene) const;
  [[nodiscard]] Vector2 totalForce(const AgentState& agent, const EgoState& ego, const SceneContext& scene) const;

 private:
  BehaviorConfig config_;
};

}  // namespace ra
