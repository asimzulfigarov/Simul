#include <filesystem>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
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

struct Options {
  bool all{false};
  std::string scenario;
  std::filesystem::path output_dir{"/tmp/ra_logs"};
  std::filesystem::path csv;
};

Options parseArgs(int argc, char** argv) {
  Options options;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--all") {
      options.all = true;
    } else if (arg == "--scenario" && i + 1 < argc) {
      options.scenario = argv[++i];
    } else if (arg == "--output-dir" && i + 1 < argc) {
      options.output_dir = argv[++i];
    } else if (arg == "--csv" && i + 1 < argc) {
      options.csv = argv[++i];
    }
  }
  return options;
}

std::filesystem::path outputPath(const std::filesystem::path& dir, const ra::Scenario& scenario) {
  return dir / (scenario.name + ".json");
}

void printHeader() {
  std::cout << "ReactiveAgents Benchmark\n";
  std::cout << "========================\n";
  std::cout << "Scenario                      | Collisions | Min Clearance | Hesitations | Crossings | Latency (us)\n";
  std::cout << "------------------------------|------------|---------------|-------------|-----------|-------------\n";
}

void printRow(const ra::ScenarioResult& result) {
  const auto& metrics = result.metrics;
  std::cout << std::left << std::setw(30) << result.scenario_name << "|"
            << std::right << std::setw(11) << metrics.collision_count << " |"
            << std::setw(12) << std::fixed << std::setprecision(2) << metrics.minimum_clearance << " m |"
            << std::setw(12) << metrics.hesitation_events << " |"
            << std::setw(10) << metrics.crossing_completions << " |"
            << std::setw(12) << std::setprecision(2) << metrics.average_update_latency_us << "\n";
}

void writeCsv(const std::filesystem::path& path, const std::vector<ra::ScenarioResult>& results) {
  if (path.empty()) {
    return;
  }
  if (!path.parent_path().empty()) {
    std::filesystem::create_directories(path.parent_path());
  }
  std::ofstream csv(path);
  csv << "scenario,collisions,minimum_clearance,hesitations,crossings,average_update_latency_us,passed\n";
  for (const auto& result : results) {
    const auto& m = result.metrics;
    csv << result.scenario_name << ',' << m.collision_count << ',' << m.minimum_clearance << ','
        << m.hesitation_events << ',' << m.crossing_completions << ',' << m.average_update_latency_us << ','
        << (result.passed ? "true" : "false") << '\n';
  }
}

ra::ScenarioResult runOne(const std::string& path, const std::filesystem::path& output_dir) {
  const auto scenario = ra::ScenarioLoader::loadFromJsonFile(path);
  const ra::ScenarioResult result = ra::Simulator().runScenario(scenario);
  ra::Simulator::writeLog(outputPath(output_dir, scenario), result.log);
  return result;
}

}  // namespace

int main(int argc, char** argv) {
  const Options options = parseArgs(argc, argv);
  std::vector<ra::ScenarioResult> results;

  if (options.all) {
    printHeader();
    for (const char* scenario_path : kBuiltInScenarios) {
      auto result = runOne(scenario_path, options.output_dir);
      printRow(result);
      results.push_back(std::move(result));
    }
    std::cout << "========================\n";
    const bool all_passed = std::all_of(results.begin(), results.end(), [](const auto& result) { return result.passed; });
    const int collisions = std::accumulate(results.begin(), results.end(), 0,
                                           [](int sum, const auto& result) {
                                             return sum + result.metrics.collision_count;
                                           });
    if (all_passed && collisions == 0) {
      std::cout << "All scenarios passed. Zero collisions across all runs.\n";
    } else {
      std::cout << "One or more scenarios failed validation.\n";
      return 1;
    }
    writeCsv(options.csv, results);
    return 0;
  }

  if (!options.scenario.empty()) {
    const auto result = runOne(options.scenario, options.output_dir);
    printHeader();
    printRow(result);
    return result.passed ? 0 : 1;
  }

  std::cerr << "Usage: demo_runner [--scenario <path>] [--all] [--output-dir <dir>] [--csv <path>]\n";
  return 2;
}
