#include "reactive_agents/perception/scene_parser.hpp"

namespace ra {

CrossingContext SceneParser::contextForAgent(const AgentState& agent, const SceneContext& scene) {
  for (const auto& crosswalk : scene.crosswalks) {
    if (agent.pose.position().distanceTo(crosswalk.center) <= std::max(crosswalk.width, crosswalk.length)) {
      return CrossingContext::kMarkedCrosswalk;
    }
  }
  for (const auto& corridor : scene.corridors) {
    const Vector2 ab{corridor.end.x - corridor.start.x, corridor.end.y - corridor.start.y};
    const Vector2 ap{agent.pose.x - corridor.start.x, agent.pose.y - corridor.start.y};
    const double denom = std::max(1e-6, ab.dot(ab));
    const double t = clamp(ap.dot(ab) / denom, 0.0, 1.0);
    const Position2D closest{corridor.start.x + ab.x * t, corridor.start.y + ab.y * t};
    if (agent.pose.position().distanceTo(closest) <= corridor.width * 0.5) {
      return CrossingContext::kNarrowCorridor;
    }
  }
  return scene.context;
}

}  // namespace ra
