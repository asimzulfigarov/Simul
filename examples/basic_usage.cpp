#include <iostream>

#include "reactive_agents/reactive_agents.hpp"

int main() {
  ra::AgentRegistry registry;
  ra::AgentState pedestrian;
  pedestrian.type = ra::AgentType::kPedestrian;
  pedestrian.pose = {0.0, -4.0, 1.5708};
  pedestrian.velocity = {0.0, 1.2};
  pedestrian.goal = {0.0, 4.0};

  const auto ped_id = registry.addAgent(ra::AgentType::kPedestrian, pedestrian);

  ra::EgoState ego;
  ego.pose = {-10.0, 0.0, 0.0};
  ego.velocity = {5.0, 0.0};

  ra::SceneContext scene;
  scene.crosswalks.push_back({{0.0, 0.0}, 4.0, 6.0, 1.5708});
  scene.context = ra::CrossingContext::kMarkedCrosswalk;

  for (int i = 0; i < 10; ++i) {
    const auto updated = registry.updateAll(ego, scene, 0.1);
    ego.pose.x += ego.velocity.vx * 0.1;
    const auto& ped_state = updated.at(ped_id);
    std::cout << "intent=" << ra::toString(ped_state.current_intent) << " y=" << ped_state.pose.y << "\n";
  }
  return 0;
}
