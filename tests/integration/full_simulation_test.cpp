#include "reactive_agents/simulation/simulator.hpp"

#include <gtest/gtest.h>

TEST(FullSimulationTest, RunsAllDemoScenarios) {
  const char* scenarios[] = {
      "scenarios/crosswalk_yield.json",
      "scenarios/crosswalk_yield_ego_slows.json",
      "scenarios/narrow_corridor.json",
      "scenarios/cyclist_overtake.json",
      "scenarios/multi_pedestrian_intersection.json",
  };
  for (const char* path : scenarios) {
    const auto scenario = ra::ScenarioLoader::loadFromJsonFile(path);
    const auto metrics = ra::Simulator().run(scenario);
    EXPECT_EQ(metrics.collision_count, 0) << path;
    EXPECT_LT(metrics.average_update_latency_us, 1000.0) << path;
  }
}
