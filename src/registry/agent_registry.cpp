#include "reactive_agents/registry/agent_registry.hpp"

namespace ra {

AgentRegistry::AgentRegistry(BehaviorConfig config) : config_(config) {}

std::unique_ptr<IAgent> AgentRegistry::makeAgent(AgentType type) const {
  if (type == AgentType::kCyclist) {
    return std::make_unique<CyclistBehavior>(config_);
  }
  return std::make_unique<PedestrianBehavior>(config_);
}

std::uint64_t AgentRegistry::addAgent(AgentType type, const AgentState& initial_state) {
  const std::uint64_t id = initial_state.id != 0 ? initial_state.id : next_id_++;
  next_id_ = std::max(next_id_, id + 1);
  AgentState state = initial_state;
  state.id = id;
  state.type = type;
  if (type == AgentType::kCyclist) {
    state.preferred_speed = state.preferred_speed > 1.5 ? state.preferred_speed : config_.cyclist_preferred_speed;
    state.max_speed = state.max_speed > 2.5 ? state.max_speed : config_.cyclist_max_speed;
    state.radius = std::max(state.radius, 0.5);
  }
  states_[id] = state;
  agents_[id] = makeAgent(type);
  return id;
}

void AgentRegistry::removeAgent(std::uint64_t id) {
  states_.erase(id);
  agents_.erase(id);
}

std::unordered_map<std::uint64_t, AgentState> AgentRegistry::updateAll(const EgoState& ego, const SceneContext& scene, double dt) {
  for (auto& [id, agent] : agents_) {
    states_[id] = agent->update(states_.at(id), ego, scene, dt);
  }
  return states_;
}

std::unordered_map<std::uint64_t, AgentTrajectory> AgentRegistry::predictAll(const EgoState& ego, const SceneContext& scene,
                                                                             double horizon_seconds) {
  std::unordered_map<std::uint64_t, AgentTrajectory> trajectories;
  IntentAwarePredictor predictor(config_);
  for (const auto& [id, state] : states_) {
    trajectories[id] = predictor.predict(state, ego, scene, horizon_seconds, 0.1);
  }
  return trajectories;
}

std::vector<std::pair<std::uint64_t, RiskAssessment>> AgentRegistry::assessAllRisks(const EgoState& ego,
                                                                                    const SceneContext& scene,
                                                                                    double horizon_seconds) {
  std::vector<std::pair<std::uint64_t, RiskAssessment>> risks;
  TrajectoryValidator validator;
  for (auto& [id, trajectory] : predictAll(ego, scene, horizon_seconds)) {
    risks.emplace_back(id, validator.assess(trajectory, ego, 0.1));
  }
  return risks;
}

std::size_t AgentRegistry::agentCount() const { return states_.size(); }

const AgentState& AgentRegistry::getState(std::uint64_t id) const {
  const auto it = states_.find(id);
  if (it == states_.end()) {
    throw std::out_of_range("unknown agent id");
  }
  return it->second;
}

}  // namespace ra
