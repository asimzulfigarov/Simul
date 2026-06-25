#include "reactive_agents/reactive_agents.hpp"

int main() {
  ra::AgentRegistry registry;
  ra::AgentState agent;
  agent.type = ra::AgentType::kCustom;
  agent.pose = {1.0, 1.0, 0.0};
  agent.goal = {5.0, 1.0};
  registry.addAgent(ra::AgentType::kCustom, agent);
  return registry.agentCount() == 1 ? 0 : 1;
}
