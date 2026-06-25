#include "reactive_agents/simulation/simulator.hpp"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <unordered_set>
#include <utility>

#include <nlohmann/json.hpp>

namespace ra {

Simulator::Simulator(SimulatorConfig config, BehaviorConfig behavior) : config_(std::move(config)), behavior_(behavior) {}

namespace {

std::string agentTypeToString(AgentType type) {
  switch (type) {
    case AgentType::kCyclist:
      return "cyclist";
    case AgentType::kCustom:
      return "custom";
    case AgentType::kPedestrian:
    default:
      return "pedestrian";
  }
}

AgentFrame makeAgentFrame(const AgentState& agent) {
  return {.id = agent.id,
          .type = agentTypeToString(agent.type),
          .x = agent.pose.x,
          .y = agent.pose.y,
          .yaw = agent.pose.yaw,
          .vx = agent.velocity.vx,
          .vy = agent.velocity.vy,
          .hesitation = agent.hesitation,
          .intent = toString(agent.current_intent),
          .speed = agent.velocity.speed(),
          .committed_to_crossing = agent.committed_to_crossing};
}

SimulationFrame makeFrame(double time, const EgoState& ego,
                          const std::unordered_map<std::uint64_t, AgentState>& states) {
  SimulationFrame frame;
  frame.time = time;
  frame.ego_x = ego.pose.x;
  frame.ego_y = ego.pose.y;
  frame.ego_vx = ego.velocity.vx;
  frame.ego_vy = ego.velocity.vy;
  frame.ego_speed = ego.speed();
  frame.ego_decelerating = ego.acceleration < -0.1;
  frame.agents.reserve(states.size());
  for (const auto& [_, agent] : states) {
    frame.agents.push_back(makeAgentFrame(agent));
  }
  return frame;
}

nlohmann::json metricsToJson(const SimulationMetrics& metrics) {
  return {{"collision_count", metrics.collision_count},
          {"minimum_clearance", metrics.minimum_clearance},
          {"time_to_first_conflict", metrics.time_to_first_conflict},
          {"hesitation_events", metrics.hesitation_events},
          {"total_hesitation_time", metrics.total_hesitation_time},
          {"yielding_events", metrics.yielding_events},
          {"crossing_completions", metrics.crossing_completions},
          {"trajectory_smoothness", metrics.trajectory_smoothness},
          {"speed_consistency", metrics.speed_consistency},
          {"average_update_latency_us", metrics.average_update_latency_us},
          {"average_predict_latency_us", metrics.average_predict_latency_us},
          {"total_agents_simulated", metrics.total_agents_simulated},
          {"total_steps", metrics.total_steps}};
}

nlohmann::json frameToJson(const SimulationFrame& frame) {
  nlohmann::json agents = nlohmann::json::array();
  for (const auto& agent : frame.agents) {
    agents.push_back({{"id", agent.id},
                      {"type", agent.type},
                      {"x", agent.x},
                      {"y", agent.y},
                      {"yaw", agent.yaw},
                      {"vx", agent.vx},
                      {"vy", agent.vy},
                      {"hesitation", agent.hesitation},
                      {"intent", agent.intent},
                      {"speed", agent.speed},
                      {"committed_to_crossing", agent.committed_to_crossing}});
  }
  return {{"time", frame.time},
          {"ego_x", frame.ego_x},
          {"ego_y", frame.ego_y},
          {"ego_vx", frame.ego_vx},
          {"ego_vy", frame.ego_vy},
          {"ego_speed", frame.ego_speed},
          {"ego_decelerating", frame.ego_decelerating},
          {"agents", agents}};
}

std::string formatMeters(double value) {
  std::ostringstream out;
  out << std::fixed << std::setprecision(2) << value << "m";
  return out.str();
}

}  // namespace

SimulationMetrics Simulator::run(const Scenario& scenario) {
  return runWithLog(scenario).metrics;
}

SimulationLog Simulator::runWithLog(const Scenario& scenario) {
  SimulationLog log;
  log.scenario_name = scenario.name;
  log.time_step = scenario.time_step;
  log.duration = scenario.duration_seconds;

  SimulationMetrics metrics;
  AgentRegistry registry(behavior_);
  for (const auto& agent : scenario.agents) {
    registry.addAgent(agent.type, agent);
  }

  EgoState ego = scenario.ego_initial_state;
  const int steps = std::min(config_.max_steps, static_cast<int>(scenario.duration_seconds / scenario.time_step));
  metrics.total_agents_simulated = static_cast<int>(registry.agentCount());
  metrics.total_steps = steps;

  std::chrono::duration<double, std::micro> total_update{0};
  std::unordered_set<std::uint64_t> completed_agents;
  for (int step = 0; step < steps; ++step) {
    if (scenario.ego_behavior == "decelerate_to_stop") {
      ego.acceleration = ego.speed() > 0.1 ? -1.5 : 0.0;
      const double speed = std::max(0.0, ego.speed() + ego.acceleration * scenario.time_step);
      ego.velocity = {speed * std::cos(ego.pose.yaw), speed * std::sin(ego.pose.yaw)};
    }

    const auto start = std::chrono::steady_clock::now();
    const auto states = registry.updateAll(ego, scenario.scene, scenario.time_step);
    total_update += std::chrono::steady_clock::now() - start;
    log.frames.push_back(makeFrame(ego.timestamp, ego, states));

    for (const auto& [id, agent] : states) {
      const double clearance = agent.pose.position().distanceTo(ego.pose.position());
      metrics.minimum_clearance = std::min(metrics.minimum_clearance, clearance);
      if (clearance < config_.collision_threshold) {
        ++metrics.collision_count;
        if (metrics.time_to_first_conflict == 0.0) {
          metrics.time_to_first_conflict = ego.timestamp;
        }
      }
      if (agent.current_intent == AgentIntent::kWaiting) {
        ++metrics.hesitation_events;
        metrics.total_hesitation_time += scenario.time_step;
      }
      if (agent.current_intent == AgentIntent::kYielding) {
        ++metrics.yielding_events;
      }
      if (!completed_agents.contains(id) && agent.pose.position().distanceTo(agent.goal) < 0.75) {
        ++metrics.crossing_completions;
        completed_agents.insert(id);
      }
    }

    ego.pose.x += ego.velocity.vx * scenario.time_step;
    ego.pose.y += ego.velocity.vy * scenario.time_step;
    ego.timestamp += scenario.time_step;
  }

  const double divisor = std::max(1, steps * std::max(1, metrics.total_agents_simulated));
  metrics.average_update_latency_us = total_update.count() / divisor;
  log.metrics = metrics;
  return log;
}

ScenarioResult Simulator::runScenario(const Scenario& scenario) {
  return evaluate(scenario, runWithLog(scenario));
}

ScenarioResult Simulator::evaluate(const Scenario& scenario, SimulationLog log) const {
  ScenarioResult result;
  result.scenario_name = scenario.name;
  result.metrics = log.metrics;
  result.log = std::move(log);

  if (scenario.require_no_collision && result.metrics.collision_count != 0) {
    result.failures.push_back("no_collision FAILED: got " + std::to_string(result.metrics.collision_count) +
                              " collisions, required 0");
  }
  if (result.metrics.minimum_clearance < scenario.min_clearance_meters) {
    result.failures.push_back("min_clearance_meters FAILED: got " +
                              formatMeters(result.metrics.minimum_clearance) + ", required >= " +
                              formatMeters(scenario.min_clearance_meters));
  }
  if (scenario.require_pedestrian_crosses && result.metrics.crossing_completions < 1) {
    result.failures.push_back("pedestrian_crosses FAILED: got 0 completions, required >= 1");
  }
  if (scenario.max_hesitation_time >= 0.0 && result.metrics.total_hesitation_time > scenario.max_hesitation_time) {
    result.failures.push_back("max_hesitation_time FAILED: got " +
                              std::to_string(result.metrics.total_hesitation_time) +
                              "s, required <= " + std::to_string(scenario.max_hesitation_time) + "s");
  }
  result.passed = result.failures.empty();
  return result;
}

void Simulator::writeLog(const std::filesystem::path& path, const SimulationLog& log) {
  nlohmann::json frames = nlohmann::json::array();
  for (const auto& frame : log.frames) {
    frames.push_back(frameToJson(frame));
  }
  const nlohmann::json json = {{"scenario_name", log.scenario_name},
                               {"time_step", log.time_step},
                               {"duration", log.duration},
                               {"frames", frames},
                               {"metrics", metricsToJson(log.metrics)}};
  std::filesystem::create_directories(path.parent_path());
  std::ofstream file(path);
  file << json.dump(2) << '\n';
}

}  // namespace ra
