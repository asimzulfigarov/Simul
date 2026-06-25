#include "reactive_agents/simulation/scenario.hpp"

#include <fstream>
#include <stdexcept>
#include <cstdlib>

#include <nlohmann/json.hpp>

namespace ra {

namespace {
Position2D parsePosition(const nlohmann::json& json) {
  return {json.value("x", 0.0), json.value("y", 0.0)};
}

Pose2D parsePose(const nlohmann::json& json) {
  return {json.value("x", 0.0), json.value("y", 0.0), json.value("yaw", 0.0)};
}

Velocity2D parseVelocity(const nlohmann::json& json) {
  return {json.value("vx", 0.0), json.value("vy", 0.0)};
}

AgentType parseAgentType(const std::string& value) {
  if (value == "cyclist") {
    return AgentType::kCyclist;
  }
  if (value == "custom") {
    return AgentType::kCustom;
  }
  return AgentType::kPedestrian;
}
}  // namespace

Scenario ScenarioLoader::loadFromJsonFile(const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    if (const char* test_srcdir = std::getenv("TEST_SRCDIR")) {
      file.open(std::string(test_srcdir) + "/_main/" + path);
    }
  }
  if (!file) {
    if (const char* runfiles_dir = std::getenv("RUNFILES_DIR")) {
      file.open(std::string(runfiles_dir) + "/_main/" + path);
    }
  }
  if (!file) {
    if (const char* manifest_path = std::getenv("RUNFILES_MANIFEST_FILE")) {
      std::ifstream manifest(manifest_path);
      std::string logical;
      std::string physical;
      const std::string expected = "_main/" + path;
      while (manifest >> logical >> physical) {
        if (logical == expected) {
          file.open(physical);
          break;
        }
      }
    }
  }
  if (!file) {
    if (const char* workspace = std::getenv("BUILD_WORKSPACE_DIRECTORY")) {
      file.open(std::string(workspace) + "/" + path);
    }
  }
  if (!file) {
    throw std::runtime_error("failed to open scenario: " + path);
  }
  nlohmann::json json;
  file >> json;

  Scenario scenario;
  scenario.name = json.value("name", "");
  scenario.description = json.value("description", "");
  scenario.duration_seconds = json.value("duration_seconds", 15.0);
  scenario.time_step = json.value("time_step", 0.1);
  scenario.ego_behavior = json.value("ego_behavior", nlohmann::json::object()).value("type", "constant_velocity");

  const auto ego_json = json.value("ego_initial_state", nlohmann::json::object());
  scenario.ego_initial_state.pose = parsePose(ego_json.value("pose", nlohmann::json::object()));
  scenario.ego_initial_state.velocity = parseVelocity(ego_json.value("velocity", nlohmann::json::object()));
  scenario.ego_initial_state.acceleration = ego_json.value("acceleration", 0.0);

  const auto scene_json = json.value("scene", nlohmann::json::object());
  for (const auto& item : scene_json.value("crosswalks", nlohmann::json::array())) {
    scenario.scene.crosswalks.push_back({parsePosition(item.value("center", nlohmann::json::object())),
                                         item.value("width", 4.0), item.value("length", 6.0),
                                         item.value("heading", kPi / 2.0)});
  }
  for (const auto& item : scene_json.value("corridors", nlohmann::json::array())) {
    scenario.scene.corridors.push_back({parsePosition(item.value("start", nlohmann::json::object())),
                                        parsePosition(item.value("end", nlohmann::json::object())),
                                        item.value("width", 2.5)});
  }
  scenario.scene.context = !scenario.scene.corridors.empty() ? CrossingContext::kNarrowCorridor
                                                            : (!scenario.scene.crosswalks.empty()
                                                                   ? CrossingContext::kMarkedCrosswalk
                                                                   : CrossingContext::kOpenSpace);

  for (const auto& item : json.value("agents", nlohmann::json::array())) {
    AgentState agent;
    agent.id = item.value("id", 0);
    agent.type = parseAgentType(item.value("type", "pedestrian"));
    agent.pose = parsePose(item.value("initial_pose", nlohmann::json::object()));
    agent.velocity = parseVelocity(item.value("initial_velocity", nlohmann::json::object()));
    agent.preferred_speed = item.value("preferred_speed", agent.type == AgentType::kCyclist ? 4.0 : 1.2);
    agent.max_speed = item.value("max_speed", agent.type == AgentType::kCyclist ? 6.0 : 2.0);
    agent.goal = parsePosition(item.value("goal", nlohmann::json::object()));
    scenario.agents.push_back(agent);
  }

  const auto criteria = json.value("success_criteria", nlohmann::json::object());
  scenario.require_no_collision = criteria.value("no_collision", true);
  scenario.min_clearance_meters = criteria.value("min_clearance_meters", 0.5);
  scenario.require_pedestrian_crosses = criteria.value("pedestrian_crosses", false);
  scenario.max_hesitation_time = criteria.value("max_hesitation_time", -1.0);
  return scenario;
}

}  // namespace ra
