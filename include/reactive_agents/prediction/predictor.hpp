#pragma once

#include "reactive_agents/core/agent_state.hpp"
#include "reactive_agents/core/ego_state.hpp"
#include "reactive_agents/core/scene_context.hpp"

namespace ra {

class Predictor {
 public:
  virtual ~Predictor() = default;
  virtual AgentTrajectory predict(const AgentState& agent, const EgoState& ego, const SceneContext& scene,
                                  double horizon_seconds, double dt) const = 0;
};

}  // namespace ra
