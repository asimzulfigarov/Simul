#include "reactive_agents/behavior/pedestrian_behavior.hpp"

#include <gtest/gtest.h>

TEST(PedestrianBehaviorTest, HesitatesForFastApproachingEgo) {
  ra::PedestrianBehavior behavior;
  ra::AgentState ped;
  ped.pose = {0.0, -3.0, 1.5708};
  ped.velocity = {0.0, 1.2};
  ped.goal = {0.0, 4.0};
  ra::EgoState ego;
  ego.pose = {-4.0, 0.0, 0.0};
  ego.velocity = {5.0, 0.0};
  ra::SceneContext scene;
  scene.crosswalks.push_back({{0.0, 0.0}, 4.0, 6.0, 1.5708});
  const auto updated = behavior.update(ped, ego, scene, 0.1);
  EXPECT_EQ(updated.current_intent, ra::AgentIntent::kWaiting);
  EXPECT_GT(updated.hesitation, 0.0);
}

TEST(PedestrianBehaviorTest, CrossesWhenEgoYields) {
  ra::PedestrianBehavior behavior;
  ra::AgentState ped;
  ped.pose = {0.0, -2.0, 1.5708};
  ped.velocity = {0.0, 1.2};
  ped.goal = {0.0, 4.0};
  ra::EgoState ego;
  ego.pose = {-4.0, 0.0, 0.0};
  ego.velocity = {0.1, 0.0};
  ego.acceleration = -1.0;
  ra::SceneContext scene;
  scene.crosswalks.push_back({{0.0, 0.0}, 4.0, 6.0, 1.5708});
  const auto updated = behavior.update(ped, ego, scene, 0.1);
  EXPECT_EQ(updated.current_intent, ra::AgentIntent::kCrossing);
}
