#include "reactive_agents/simulation/simulator.hpp"

#include <chrono>

namespace ra {

Simulator::Simulator(SimulatorConfig config, BehaviorConfig behavior) : config_(std::move(config)), behavior_(behavior) {}

SimulationMetrics Simulator::run(const Scenario& scenario) {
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
  for (int step = 0; step < steps; ++step) {
    if (scenario.ego_behavior == "decelerate_to_stop") {
      ego.acceleration = ego.speed() > 0.1 ? -1.5 : 0.0;
      const double speed = std::max(0.0, ego.speed() + ego.acceleration * scenario.time_step);
      ego.velocity = {speed * std::cos(ego.pose.yaw), speed * std::sin(ego.pose.yaw)};
    }

    const auto start = std::chrono::steady_clock::now();
    const auto states = registry.updateAll(ego, scenario.scene, scenario.time_step);
    total_update += std::chrono::steady_clock::now() - start;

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
      if (agent.committed_to_crossing && agent.pose.position().distanceTo(agent.goal) < 0.75) {
        ++metrics.crossing_completions;
      }
    }

    ego.pose.x += ego.velocity.vx * scenario.time_step;
    ego.pose.y += ego.velocity.vy * scenario.time_step;
    ego.timestamp += scenario.time_step;
  }

  const double divisor = std::max(1, steps * std::max(1, metrics.total_agents_simulated));
  metrics.average_update_latency_us = total_update.count() / divisor;
  return metrics;
}

}  // namespace ra
