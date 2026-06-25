#include "reactive_agents/simulation/simulator.hpp"

#include <gtest/gtest.h>

TEST(ScenarioValidationTest, PassingScenarioHasNoFailures) {
  const auto scenario = ra::ScenarioLoader::loadFromJsonFile("scenarios/crosswalk_yield.json");
  const auto result = ra::Simulator().runScenario(scenario);
  EXPECT_TRUE(result.passed);
  EXPECT_TRUE(result.failures.empty());
}

TEST(ScenarioValidationTest, CollisionFailureIsReported) {
  ra::Scenario scenario;
  scenario.name = "forced_collision";
  scenario.duration_seconds = 0.2;
  scenario.ego_initial_state.pose = {0.0, 0.0, 0.0};
  scenario.ego_initial_state.velocity = {0.0, 0.0};
  scenario.require_no_collision = true;
  scenario.min_clearance_meters = 0.0;
  ra::AgentState agent;
  agent.pose = {0.0, 0.0, 0.0};
  scenario.agents.push_back(agent);
  const auto result = ra::Simulator().runScenario(scenario);
  EXPECT_FALSE(result.passed);
  ASSERT_FALSE(result.failures.empty());
  EXPECT_NE(result.failures.front().find("no_collision FAILED"), std::string::npos);
}

TEST(ScenarioValidationTest, ClearanceFailureIsReported) {
  ra::Scenario scenario;
  scenario.name = "clearance_failure";
  scenario.duration_seconds = 0.2;
  scenario.ego_initial_state.pose = {0.0, 0.0, 0.0};
  scenario.ego_initial_state.velocity = {0.0, 0.0};
  scenario.require_no_collision = false;
  scenario.min_clearance_meters = 10.0;
  ra::AgentState agent;
  agent.pose = {1.0, 0.0, 0.0};
  scenario.agents.push_back(agent);
  const auto result = ra::Simulator().runScenario(scenario);
  EXPECT_FALSE(result.passed);
  EXPECT_NE(result.failures.front().find("min_clearance_meters FAILED"), std::string::npos);
}

TEST(ScenarioValidationTest, DefaultScenariosPass) {
  const char* scenarios[] = {
      "scenarios/crosswalk_yield.json",
      "scenarios/crosswalk_yield_ego_slows.json",
      "scenarios/narrow_corridor.json",
      "scenarios/cyclist_overtake.json",
      "scenarios/multi_pedestrian_intersection.json",
  };
  for (const char* path : scenarios) {
    const auto result = ra::Simulator().runScenario(ra::ScenarioLoader::loadFromJsonFile(path));
    EXPECT_TRUE(result.passed) << path;
  }
}
