// pybind11 bindings entry point. Build this target with a pybind11-enabled Bazel
// toolchain or package system; the C++ core does not require Python at runtime.
#include "reactive_agents/reactive_agents.hpp"

#ifdef REACTIVE_AGENTS_WITH_PYBIND11
#include <pybind11/pybind11.h>

namespace py = pybind11;

PYBIND11_MODULE(reactive_agents, m) {
  py::enum_<ra::AgentType>(m, "AgentType")
      .value("kPedestrian", ra::AgentType::kPedestrian)
      .value("kCyclist", ra::AgentType::kCyclist)
      .value("kCustom", ra::AgentType::kCustom);
  py::enum_<ra::AgentIntent>(m, "AgentIntent")
      .value("kUnknown", ra::AgentIntent::kUnknown)
      .value("kCrossing", ra::AgentIntent::kCrossing)
      .value("kWaiting", ra::AgentIntent::kWaiting)
      .value("kYielding", ra::AgentIntent::kYielding)
      .value("kContinuing", ra::AgentIntent::kContinuing)
      .value("kEvading", ra::AgentIntent::kEvading)
      .value("kStopped", ra::AgentIntent::kStopped);
  py::class_<ra::Position2D>(m, "Position2D")
      .def(py::init<>())
      .def_readwrite("x", &ra::Position2D::x)
      .def_readwrite("y", &ra::Position2D::y);
  py::class_<ra::Pose2D>(m, "Pose2D")
      .def(py::init<>())
      .def_readwrite("x", &ra::Pose2D::x)
      .def_readwrite("y", &ra::Pose2D::y)
      .def_readwrite("yaw", &ra::Pose2D::yaw);
  py::class_<ra::Velocity2D>(m, "Velocity2D")
      .def(py::init<>())
      .def_readwrite("vx", &ra::Velocity2D::vx)
      .def_readwrite("vy", &ra::Velocity2D::vy);
  py::class_<ra::BehaviorConfig>(m, "BehaviorConfig").def(py::init<>());
  py::class_<ra::AgentState>(m, "AgentState")
      .def(py::init<>())
      .def_readwrite("type", &ra::AgentState::type)
      .def_readwrite("pose", &ra::AgentState::pose)
      .def_readwrite("velocity", &ra::AgentState::velocity)
      .def_readwrite("goal", &ra::AgentState::goal)
      .def_readwrite("current_intent", &ra::AgentState::current_intent);
  py::class_<ra::AgentRegistry>(m, "AgentRegistry")
      .def(py::init<ra::BehaviorConfig>())
      .def("add_agent", &ra::AgentRegistry::addAgent)
      .def("agent_count", &ra::AgentRegistry::agentCount);
}
#endif
