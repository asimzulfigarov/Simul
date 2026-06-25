#pragma once

#include <memory>
#include <stdexcept>
#include <unordered_map>
#include <utility>

#include "reactive_agents/behavior/cyclist_behavior.hpp"
#include "reactive_agents/behavior/pedestrian_behavior.hpp"
#include "reactive_agents/prediction/intent_aware_predictor.hpp"
#include "reactive_agents/trajectory/validator.hpp"

namespace ra {

class AgentRegistry {
 public:
  explicit AgentRegistry(BehaviorConfig config = {});
  std::uint64_t addAgent(AgentType type, const AgentState& initial_state);
  void removeAgent(std::uint64_t id);
  std::unordered_map<std::uint64_t, AgentState> updateAll(const EgoState& ego, const SceneContext& scene, double dt);
  std::unordered_map<std::uint64_t, AgentTrajectory> predictAll(const EgoState& ego, const SceneContext& scene,
                                                                double horizon_seconds);
  std::vector<std::pair<std::uint64_t, RiskAssessment>> assessAllRisks(const EgoState& ego, const SceneContext& scene,
                                                                       double horizon_seconds);
  [[nodiscard]] std::size_t agentCount() const;
  [[nodiscard]] const AgentState& getState(std::uint64_t id) const;

 private:
  [[nodiscard]] std::unique_ptr<IAgent> makeAgent(AgentType type) const;

  BehaviorConfig config_;
  std::unordered_map<std::uint64_t, AgentState> states_;
  std::unordered_map<std::uint64_t, std::unique_ptr<IAgent>> agents_;
  std::uint64_t next_id_{1};
};

}  // namespace ra
