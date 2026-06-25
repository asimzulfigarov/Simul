#pragma once

#include <limits>

namespace ra {

struct SimulationMetrics {
  int collision_count{0};
  double minimum_clearance{std::numeric_limits<double>::infinity()};
  double time_to_first_conflict{0.0};
  int hesitation_events{0};
  double total_hesitation_time{0.0};
  int yielding_events{0};
  int crossing_completions{0};
  double trajectory_smoothness{0.0};
  double speed_consistency{0.0};
  double average_update_latency_us{0.0};
  double average_predict_latency_us{0.0};
  int total_agents_simulated{0};
  int total_steps{0};
};

}  // namespace ra
