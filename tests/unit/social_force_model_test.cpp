#include "reactive_agents/behavior/social_force_model.hpp"

#include <gtest/gtest.h>

TEST(SocialForceModelTest, RepulsionPointsAwayFromEgo) {
  ra::SocialForceModel model;
  ra::AgentState agent;
  agent.pose = {1.0, 0.0, 0.0};
  ra::EgoState ego;
  ego.pose = {0.0, 0.0, 0.0};
  const auto force = model.egoRepulsion(agent, ego);
  EXPECT_GT(force.x, 0.0);
}

TEST(SocialForceModelTest, ForceIsClamped) {
  ra::BehaviorConfig config;
  config.max_acceleration = 0.5;
  config.ego_force_strength = 100.0;
  ra::SocialForceModel model(config);
  ra::AgentState agent;
  agent.pose = {0.1, 0.0, 0.0};
  agent.goal = {100.0, 0.0};
  ra::EgoState ego;
  const auto force = model.totalForce(agent, ego, {});
  EXPECT_LE(force.norm(), 0.5001);
}
