#include "reactive_agents/simulation/simulator.hpp"

#include <filesystem>
#include <fstream>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

namespace {

ra::Scenario sampleScenario() {
  return ra::ScenarioLoader::loadFromJsonFile("scenarios/crosswalk_yield.json");
}

}  // namespace

TEST(SimulationLogTest, RunWithLogProducesSameMetricsAsRun) {
  const auto scenario = sampleScenario();
  ra::Simulator simulator;
  const auto metrics = simulator.run(scenario);
  const auto log = simulator.runWithLog(scenario);
  EXPECT_EQ(metrics.collision_count, log.metrics.collision_count);
  EXPECT_EQ(metrics.total_steps, log.metrics.total_steps);
  EXPECT_EQ(metrics.total_agents_simulated, log.metrics.total_agents_simulated);
}

TEST(SimulationLogTest, FrameCountEqualsStepsAndTimestampsIncrease) {
  const auto log = ra::Simulator().runWithLog(sampleScenario());
  ASSERT_EQ(log.frames.size(), static_cast<std::size_t>(log.metrics.total_steps));
  for (std::size_t i = 1; i < log.frames.size(); ++i) {
    EXPECT_GT(log.frames[i].time, log.frames[i - 1].time);
  }
}

TEST(SimulationLogTest, AllAgentsAppearAndIntentStringsArePresent) {
  const auto log = ra::Simulator().runWithLog(sampleScenario());
  ASSERT_FALSE(log.frames.empty());
  for (const auto& frame : log.frames) {
    ASSERT_EQ(frame.agents.size(), 1);
    EXPECT_FALSE(frame.agents.front().intent.empty());
  }
}

TEST(SimulationLogTest, WriteLogProducesParseableJson) {
  const auto log = ra::Simulator().runWithLog(sampleScenario());
  const std::filesystem::path path = std::filesystem::temp_directory_path() / "ra_simulation_log_test.json";
  ra::Simulator::writeLog(path, log);
  std::ifstream file(path);
  nlohmann::json json;
  file >> json;
  EXPECT_EQ(json.at("scenario_name").get<std::string>(), log.scenario_name);
  EXPECT_TRUE(json.at("frames").is_array());
  EXPECT_TRUE(json.at("metrics").is_object());
}
