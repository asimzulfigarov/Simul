#include "reactive_agents/simulation/simulator.hpp"

#include <gtest/gtest.h>

TEST(CrosswalkScenarioTest, FastEgoCausesHesitation) {
  ra::Scenario scenario = ra::ScenarioLoader::loadFromJsonFile("scenarios/crosswalk_yield.json");
  ra::Simulator simulator;
  const auto metrics = simulator.run(scenario);
  EXPECT_GT(metrics.hesitation_events, 0);
  EXPECT_EQ(metrics.collision_count, 0);
}

TEST(CrosswalkScenarioTest, YieldingEgoAllowsCrossing) {
  ra::Scenario scenario = ra::ScenarioLoader::loadFromJsonFile("scenarios/crosswalk_yield_ego_slows.json");
  ra::Simulator simulator;
  const auto metrics = simulator.run(scenario);
  EXPECT_EQ(metrics.collision_count, 0);
}
