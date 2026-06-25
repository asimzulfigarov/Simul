#include "reactive_agents/simulation/simulator.hpp"

#include <gtest/gtest.h>

namespace {

ra::ScenarioResult run(const char* path, bool reactive) {
  ra::BehaviorConfig config;
  config.use_reactive_behavior = reactive;
  return ra::Simulator({}, config).runScenario(ra::ScenarioLoader::loadFromJsonFile(path));
}

}  // namespace

TEST(BaselineComparisonTest, ReactiveIsNoWorseOnCoreSafetyMetrics) {
  const char* scenarios[] = {
      "scenarios/crosswalk_yield.json",
      "scenarios/crosswalk_yield_ego_slows.json",
      "scenarios/narrow_corridor.json",
      "scenarios/cyclist_overtake.json",
      "scenarios/multi_pedestrian_intersection.json",
  };
  for (const char* path : scenarios) {
    const auto baseline = run(path, false);
    const auto reactive = run(path, true);
    EXPECT_LE(reactive.metrics.collision_count, baseline.metrics.collision_count) << path;
    EXPECT_GE(reactive.metrics.minimum_clearance + 1e-6, baseline.metrics.minimum_clearance) << path;
    EXPECT_EQ(baseline.metrics.hesitation_events, 0) << path;
  }
}

TEST(BaselineComparisonTest, ReactiveHesitatesInCrosswalkScenarios) {
  EXPECT_GT(run("scenarios/crosswalk_yield.json", true).metrics.hesitation_events, 0);
  EXPECT_EQ(run("scenarios/crosswalk_yield.json", false).metrics.hesitation_events, 0);
}
