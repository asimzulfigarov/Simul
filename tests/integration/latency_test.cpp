#include "reactive_agents/simulation/simulator.hpp"

#include <gtest/gtest.h>

TEST(LatencyTest, CrosswalkAverageUpdateLatencyStaysBelowGate) {
  const auto scenario = ra::ScenarioLoader::loadFromJsonFile("scenarios/crosswalk_yield.json");
  double total = 0.0;
  for (int i = 0; i < 100; ++i) {
    total += ra::Simulator().run(scenario).average_update_latency_us;
  }
  EXPECT_LT(total / 100.0, 500.0);
}
