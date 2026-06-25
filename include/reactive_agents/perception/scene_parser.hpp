#pragma once

#include "reactive_agents/core/agent_state.hpp"
#include "reactive_agents/core/scene_context.hpp"

namespace ra {

class SceneParser {
 public:
  [[nodiscard]] static CrossingContext contextForAgent(const AgentState& agent, const SceneContext& scene);
};

}  // namespace ra
