#include "reactive_agents/simulation/simulator.hpp"

#include <filesystem>

#include <gtest/gtest.h>

TEST(DemoRunnerTest, AllScenariosRunAndWriteLogs) {
  const char* scenarios[] = {
      "scenarios/crosswalk_yield.json",
      "scenarios/crosswalk_yield_ego_slows.json",
      "scenarios/narrow_corridor.json",
      "scenarios/cyclist_overtake.json",
      "scenarios/multi_pedestrian_intersection.json",
      "scenarios/crowded_intersection.json",
      "scenarios/cyclist_narrow_pass.json",
  };
  const auto output_dir = std::filesystem::temp_directory_path() / "ra_demo_runner_test";
  for (const char* path : scenarios) {
    const auto scenario = ra::ScenarioLoader::loadFromJsonFile(path);
    const auto result = ra::Simulator().runScenario(scenario);
    EXPECT_TRUE(result.passed) << path;
    EXPECT_EQ(result.metrics.collision_count, 0) << path;
    EXPECT_GT(result.metrics.minimum_clearance, 0.3) << path;
    const auto log_path = output_dir / (scenario.name + ".json");
    ra::Simulator::writeLog(log_path, result.log);
    EXPECT_TRUE(std::filesystem::exists(log_path));
  }
}
