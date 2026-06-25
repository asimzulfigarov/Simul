#include "reactive_agents/perception/ego_observer.hpp"

#include <gtest/gtest.h>

TEST(EgoObserverTest, DetectsApproachSpeed) {
  ra::EgoState ego;
  ego.pose = {-5.0, 0.0, 0.0};
  ego.velocity = {4.0, 0.0};
  ra::AgentState agent;
  agent.pose = {0.0, 0.0, 0.0};
  EXPECT_GT(ra::EgoObserver::approachSpeed(ego, agent), 3.9);
  EXPECT_TRUE(ra::EgoObserver::isApproaching(ego, agent));
}

TEST(EgoObserverTest, YieldingRequiresSlowOrDecelerating) {
  ra::EgoState ego;
  ego.velocity = {0.2, 0.0};
  ego.acceleration = -0.2;
  EXPECT_TRUE(ego.isYielding());
}
