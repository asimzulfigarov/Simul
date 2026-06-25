#include "reactive_agents/simulation/simulator.hpp"

#include <gtest/gtest.h>

TEST(CorridorScenarioTest, RunsNarrowCorridor) {
  ra::Scenario scenario = ra::ScenarioLoader::loadFromJsonFile("scenarios/narrow_corridor.json");
  ra::Simulator simulator;
  const auto metrics = simulator.run(scenario);
  EXPECT_EQ(metrics.collision_count, 0);
  EXPECT_GT(metrics.minimum_clearance, 0.4);
}
