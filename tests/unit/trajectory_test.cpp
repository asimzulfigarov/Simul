#include "reactive_agents/trajectory/generator.hpp"
#include "reactive_agents/trajectory/smoother.hpp"
#include "reactive_agents/trajectory/validator.hpp"

#include <gtest/gtest.h>

TEST(TrajectoryTest, LengthMatchesHorizon) {
  ra::AgentState agent;
  agent.velocity = {1.0, 0.0};
  ra::TrajectoryGenerator generator;
  const auto trajectory = generator.generateConstantVelocity(agent, 1.0, 0.1);
  EXPECT_EQ(trajectory.states.size(), 11);
  EXPECT_DOUBLE_EQ(trajectory.states.back().time_from_start, 1.0);
}

TEST(TrajectoryTest, ValidatorComputesRisk) {
  ra::AgentState agent;
  agent.velocity = {1.0, 0.0};
  ra::TrajectoryGenerator generator;
  const auto trajectory = generator.generateConstantVelocity(agent, 1.0, 0.1);
  ra::EgoState ego;
  ego.pose = {0.0, 0.2, 0.0};
  ra::TrajectoryValidator validator;
  EXPECT_GT(validator.assess(trajectory, ego, 0.1).collision_probability, 0.0);
}
