#pragma once

#include <cmath>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace ra {

constexpr double kPi = 3.14159265358979323846;

struct Vector2 {
  double x{0.0};
  double y{0.0};

  [[nodiscard]] double norm() const { return std::hypot(x, y); }
  [[nodiscard]] Vector2 normalized() const {
    const double n = norm();
    return n > 1e-9 ? Vector2{x / n, y / n} : Vector2{};
  }
  [[nodiscard]] double dot(const Vector2& other) const { return x * other.x + y * other.y; }
};

inline Vector2 operator+(Vector2 a, Vector2 b) { return {a.x + b.x, a.y + b.y}; }
inline Vector2 operator-(Vector2 a, Vector2 b) { return {a.x - b.x, a.y - b.y}; }
inline Vector2 operator*(Vector2 a, double s) { return {a.x * s, a.y * s}; }
inline Vector2 operator/(Vector2 a, double s) { return {a.x / s, a.y / s}; }

struct Position2D {
  double x{0.0};
  double y{0.0};

  [[nodiscard]] Vector2 toVector() const { return {x, y}; }
  [[nodiscard]] double distanceTo(const Position2D& other) const { return std::hypot(x - other.x, y - other.y); }
  [[nodiscard]] double angleTo(const Position2D& other) const { return std::atan2(other.y - y, other.x - x); }
};

struct Pose2D {
  double x{0.0};
  double y{0.0};
  double yaw{0.0};

  [[nodiscard]] Position2D position() const { return {x, y}; }
  [[nodiscard]] Vector2 forward() const { return {std::cos(yaw), std::sin(yaw)}; }
};

struct Velocity2D {
  double vx{0.0};
  double vy{0.0};

  [[nodiscard]] double speed() const { return std::hypot(vx, vy); }
  [[nodiscard]] double heading() const { return std::atan2(vy, vx); }
  [[nodiscard]] Vector2 toVector() const { return {vx, vy}; }
};

enum class AgentType { kPedestrian, kCyclist, kCustom };
enum class AgentIntent { kUnknown, kCrossing, kWaiting, kYielding, kContinuing, kEvading, kStopped };
enum class CrossingContext { kNone, kMarkedCrosswalk, kUnmarkedCrossing, kNarrowCorridor, kOpenSpace, kIntersection };

struct TrajectoryState {
  Pose2D pose;
  Velocity2D velocity;
  double time_from_start{0.0};
  AgentIntent intent{AgentIntent::kUnknown};
  double confidence{1.0};
};

struct AgentTrajectory {
  std::uint64_t agent_id{0};
  AgentType agent_type{AgentType::kPedestrian};
  std::vector<TrajectoryState> states;
  double duration{0.0};
  AgentIntent dominant_intent{AgentIntent::kUnknown};
  double risk_score{0.0};
};

struct RiskAssessment {
  double collision_probability{0.0};
  double time_to_conflict{std::numeric_limits<double>::infinity()};
  double minimum_clearance{std::numeric_limits<double>::infinity()};
  AgentIntent predicted_intent{AgentIntent::kUnknown};
};

[[nodiscard]] inline double clamp(double value, double lo, double hi) {
  return value < lo ? lo : (value > hi ? hi : value);
}

[[nodiscard]] inline std::string toString(AgentIntent intent) {
  switch (intent) {
    case AgentIntent::kCrossing: return "crossing";
    case AgentIntent::kWaiting: return "waiting";
    case AgentIntent::kYielding: return "yielding";
    case AgentIntent::kContinuing: return "continuing";
    case AgentIntent::kEvading: return "evading";
    case AgentIntent::kStopped: return "stopped";
    default: return "unknown";
  }
}

}  // namespace ra
