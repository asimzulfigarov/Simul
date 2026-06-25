#include "reactive_agents/registry/agent_registry.hpp"

#include <gtest/gtest.h>

TEST(AgentRegistryTest, AddRemoveAndUpdate) {
  ra::AgentRegistry registry;
  ra::AgentState ped;
  ped.pose = {0.0, -4.0, 1.5708};
  ped.velocity = {0.0, 1.2};
  ped.goal = {0.0, 4.0};
  const auto id = registry.addAgent(ra::AgentType::kPedestrian, ped);
  EXPECT_EQ(registry.agentCount(), 1);
  const auto states = registry.updateAll({}, {}, 0.1);
  EXPECT_NE(states.find(id), states.end());
  registry.removeAgent(id);
  EXPECT_EQ(registry.agentCount(), 0);
}

TEST(AgentRegistryTest, PredictsAllAgents) {
  ra::AgentRegistry registry;
  ra::AgentState ped;
  ped.goal = {5.0, 0.0};
  const auto id = registry.addAgent(ra::AgentType::kPedestrian, ped);
  const auto predictions = registry.predictAll({}, {}, 1.0);
  EXPECT_NE(predictions.find(id), predictions.end());
}
