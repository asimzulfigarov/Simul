#include "reactive_agents/behavior/cyclist_behavior.hpp"

#include <gtest/gtest.h>

TEST(CyclistBehaviorTest, SwervesAwayFromCloseOvertake) {
  ra::CyclistBehavior behavior;
  ra::AgentState cyclist;
  cyclist.type = ra::AgentType::kCyclist;
  cyclist.pose = {0.0, 0.0, 0.0};
  cyclist.velocity = {4.0, 0.0};
  cyclist.goal = {30.0, 0.0};
  cyclist.max_speed = 6.0;
  ra::EgoState ego;
  ego.pose = {-2.0, 0.8, 0.0};
  ego.velocity = {7.0, 0.0};
  const auto updated = behavior.update(cyclist, ego, {}, 0.1);
  EXPECT_EQ(updated.current_intent, ra::AgentIntent::kEvading);
  EXPECT_LT(updated.velocity.vy, 0.0);
}
