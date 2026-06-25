#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include "reactive_agents/behavior/cyclist_behavior.hpp"
#include "reactive_agents/behavior/pedestrian_behavior.hpp"
#include "reactive_agents/prediction/intent_aware_predictor.hpp"
#include "reactive_agents/prediction/social_force_predictor.hpp"
#include "reactive_agents/reactive_agents.hpp"

namespace {

template <typename Fn>
double measureUs(int iterations, Fn fn) {
  const auto start = std::chrono::steady_clock::now();
  for (int i = 0; i < iterations; ++i) {
    fn();
  }
  const auto elapsed = std::chrono::steady_clock::now() - start;
  return std::chrono::duration<double, std::micro>(elapsed).count() / iterations;
}

ra::AgentState pedestrianState() {
  ra::AgentState agent;
  agent.pose = {0.0, -4.0, 1.5708};
  agent.velocity = {0.0, 1.2};
  agent.goal = {0.0, 4.0};
  return agent;
}

ra::AgentState cyclistState() {
  ra::AgentState agent;
  agent.type = ra::AgentType::kCyclist;
  agent.pose = {0.0, 0.0, 0.0};
  agent.velocity = {4.0, 0.0};
  agent.goal = {30.0, 0.0};
  agent.max_speed = 6.0;
  return agent;
}

ra::EgoState egoState() {
  ra::EgoState ego;
  ego.pose = {-5.0, 0.0, 0.0};
  ego.velocity = {5.0, 0.0};
  return ego;
}

ra::SceneContext crosswalkScene() {
  ra::SceneContext scene;
  scene.crosswalks.push_back({{0.0, 0.0}, 4.0, 6.0, 1.5708});
  scene.context = ra::CrossingContext::kMarkedCrosswalk;
  return scene;
}

void print(const std::string& name, double us) {
  std::cout << name << ": " << us << " us\n";
}

}  // namespace

int main() {
  const auto ego = egoState();
  const auto scene = crosswalkScene();
  print("BM_SinglePedestrianUpdate", measureUs(10000, [&] {
          static ra::PedestrianBehavior behavior;
          auto agent = pedestrianState();
          behavior.update(agent, ego, scene, 0.1);
        }));
  print("BM_SingleCyclistUpdate", measureUs(10000, [&] {
          static ra::CyclistBehavior behavior;
          auto agent = cyclistState();
          behavior.update(agent, ego, scene, 0.1);
        }));
  for (int count : {1, 5, 10, 20}) {
    print("BM_RegistryUpdate_" + std::to_string(count) + "Agents", measureUs(1000, [&] {
            ra::AgentRegistry registry;
            for (int i = 0; i < count; ++i) {
              auto agent = pedestrianState();
              agent.pose.x += i * 0.5;
              registry.addAgent(ra::AgentType::kPedestrian, agent);
            }
            registry.updateAll(ego, scene, 0.1);
          }));
  }
  print("BM_IntentAwarePrediction_3s", measureUs(1000, [&] {
          ra::IntentAwarePredictor predictor;
          const auto trajectory = predictor.predict(pedestrianState(), ego, scene, 3.0, 0.1);
          (void)trajectory;
        }));
  print("BM_SocialForcePrediction_3s", measureUs(1000, [&] {
          ra::SocialForcePredictor predictor;
          const auto trajectory = predictor.predict(pedestrianState(), ego, scene, 3.0, 0.1);
          (void)trajectory;
        }));
  print("BM_FullScenario_CrosswalkYield", measureUs(100, [&] {
          const auto scenario = ra::ScenarioLoader::loadFromJsonFile("scenarios/crosswalk_yield.json");
          const auto metrics = ra::Simulator().run(scenario);
          (void)metrics;
        }));
  return 0;
}
