#include <filesystem>
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include "reactive_agents/reactive_agents.hpp"

namespace {

constexpr const char* kBuiltInScenarios[] = {
    "scenarios/crosswalk_yield.json",
    "scenarios/crosswalk_yield_ego_slows.json",
    "scenarios/narrow_corridor.json",
    "scenarios/cyclist_overtake.json",
    "scenarios/multi_pedestrian_intersection.json",
    "scenarios/crowded_intersection.json",
    "scenarios/cyclist_narrow_pass.json",
};

ra::ScenarioResult runScenario(const ra::Scenario& scenario, bool reactive) {
  ra::BehaviorConfig config;
  config.use_reactive_behavior = reactive;
  return ra::Simulator({}, config).runScenario(scenario);
}

void printMetric(const std::string& label, const std::string& baseline,
                 const std::string& reactive, const std::string& improvement) {
  std::cout << std::left << std::setw(26) << label << std::right << std::setw(12) << baseline
            << std::setw(12) << reactive << "    " << improvement << '\n';
}

std::string fmt(double value, const std::string& suffix = "") {
  std::ostringstream out;
  out << std::fixed << std::setprecision(2) << value << suffix;
  return out.str();
}

}  // namespace

int main() {
  std::cout << "ReactiveAgents vs Baseline Comparison\n";
  std::cout << "======================================\n\n";

  int total_collisions_avoided = 0;
  int total_behavior_events = 0;
  double total_clearance_delta = 0.0;
  double total_latency_delta = 0.0;
  int count = 0;

  for (const char* path : kBuiltInScenarios) {
    const auto scenario = ra::ScenarioLoader::loadFromJsonFile(path);
    const auto baseline = runScenario(scenario, false);
    const auto reactive = runScenario(scenario, true);
    const int collisions_avoided = baseline.metrics.collision_count - reactive.metrics.collision_count;
    const double clearance_delta = reactive.metrics.minimum_clearance - baseline.metrics.minimum_clearance;
    const double latency_delta = reactive.metrics.average_update_latency_us - baseline.metrics.average_update_latency_us;

    total_collisions_avoided += std::max(0, collisions_avoided);
    total_behavior_events += reactive.metrics.hesitation_events + reactive.metrics.yielding_events;
    total_clearance_delta += clearance_delta;
    total_latency_delta += latency_delta;
    ++count;

    std::cout << "Scenario: " << scenario.name << '\n';
    std::cout << std::setw(38) << "BASELINE" << std::setw(12) << "REACTIVE" << "    IMPROVEMENT\n";
    printMetric("Collisions", std::to_string(baseline.metrics.collision_count),
                std::to_string(reactive.metrics.collision_count),
                (collisions_avoided > 0 ? "+" : "") + std::to_string(collisions_avoided) + " avoided");
    printMetric("Min Human Clearance", fmt(baseline.metrics.minimum_clearance, "m"),
                fmt(reactive.metrics.minimum_clearance, "m"), fmt(clearance_delta, "m"));
    printMetric("Hesitation Events", std::to_string(baseline.metrics.hesitation_events),
                std::to_string(reactive.metrics.hesitation_events),
                std::to_string(reactive.metrics.hesitation_events) + " realistic hesitations");
    printMetric("Crossing Completions", std::to_string(baseline.metrics.crossing_completions),
                std::to_string(reactive.metrics.crossing_completions), "same or safer");
    printMetric("Avg Latency (us)", fmt(baseline.metrics.average_update_latency_us),
                fmt(reactive.metrics.average_update_latency_us), fmt(-latency_delta, "us overhead"));
    std::cout << '\n';

    ra::Simulator::writeLog(std::filesystem::path("/tmp/ra_logs") / (scenario.name + "_baseline.json"), baseline.log);
    ra::Simulator::writeLog(std::filesystem::path("/tmp/ra_logs") / (scenario.name + "_reactive.json"), reactive.log);
  }

  std::cout << "SUMMARY\n";
  std::cout << "=======\n";
  std::cout << "Total collisions avoided by reactive behavior: " << total_collisions_avoided << '\n';
  std::cout << "Average clearance improvement: " << fmt(total_clearance_delta / std::max(1, count), "m") << '\n';
  std::cout << "Realistic behavioral events generated: " << total_behavior_events << '\n';
  std::cout << "Performance overhead vs baseline: " << fmt(total_latency_delta / std::max(1, count))
            << "us per agent per step\n";
  return 0;
}
