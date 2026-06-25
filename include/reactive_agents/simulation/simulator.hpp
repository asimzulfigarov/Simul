#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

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

struct AgentFrame {
  std::uint64_t id{0};
  std::string type;
  double x{0.0};
  double y{0.0};
  double yaw{0.0};
  double vx{0.0};
  double vy{0.0};
  double hesitation{0.0};
  std::string intent;
  double speed{0.0};
  bool committed_to_crossing{false};
};

struct SimulationFrame {
  double time{0.0};
  double ego_x{0.0};
  double ego_y{0.0};
  double ego_vx{0.0};
  double ego_vy{0.0};
  double ego_speed{0.0};
  bool ego_decelerating{false};
  std::vector<AgentFrame> agents;
};

struct SimulationLog {
  std::string scenario_name;
  double time_step{0.1};
  double duration{0.0};
  std::vector<SimulationFrame> frames;
  SimulationMetrics metrics;
};

struct ScenarioResult {
  std::string scenario_name;
  bool passed{false};
  SimulationMetrics metrics;
  SimulationLog log;
  std::vector<std::string> failures;
};

class Simulator {
 public:
  explicit Simulator(SimulatorConfig config = {}, BehaviorConfig behavior = {});
  [[nodiscard]] SimulationMetrics run(const Scenario& scenario);
  [[nodiscard]] SimulationLog runWithLog(const Scenario& scenario);
  [[nodiscard]] ScenarioResult runScenario(const Scenario& scenario);
  static void writeLog(const std::filesystem::path& path, const SimulationLog& log);

 private:
  [[nodiscard]] ScenarioResult evaluate(const Scenario& scenario, SimulationLog log) const;

  SimulatorConfig config_;
  BehaviorConfig behavior_;
};

}  // namespace ra
