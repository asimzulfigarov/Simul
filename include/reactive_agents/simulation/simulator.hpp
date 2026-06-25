#pragma once

#include <string>

#include "reactive_agents/registry/agent_registry.hpp"
#include "reactive_agents/simulation/metrics.hpp"
#include "reactive_agents/simulation/scenario.hpp"

namespace ra {

struct SimulatorConfig {
  double time_step{0.1};
  int max_steps{300};
  double collision_threshold{0.5};
  bool record_full_trajectories{true};
  bool enable_visualization{false};
  std::string output_csv_path{""};
};

class Simulator {
 public:
  explicit Simulator(SimulatorConfig config = {}, BehaviorConfig behavior = {});
  [[nodiscard]] SimulationMetrics run(const Scenario& scenario);

 private:
  SimulatorConfig config_;
  BehaviorConfig behavior_;
};

}  // namespace ra
