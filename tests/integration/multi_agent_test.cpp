#include "reactive_agents/simulation/simulator.hpp"

#include <gtest/gtest.h>

TEST(MultiAgentTest, RunsIntersectionWithoutCollision) {
  ra::Scenario scenario = ra::ScenarioLoader::loadFromJsonFile("scenarios/multi_pedestrian_intersection.json");
  ra::Simulator simulator;
  const auto metrics = simulator.run(scenario);
  EXPECT_EQ(metrics.total_agents_simulated, 3);
  EXPECT_EQ(metrics.collision_count, 0);
}
