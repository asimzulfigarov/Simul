#pragma once

#include <vector>

#include "reactive_agents/core/types.hpp"

namespace ra {

struct Crosswalk {
  Position2D center;
  double width{4.0};
  double length{6.0};
  double heading{kPi / 2.0};
};

struct Corridor {
  Position2D start;
  Position2D end;
  double width{2.5};
};

struct StaticObstacle {
  Position2D center;
  double radius{0.5};
};

struct SceneContext {
  CrossingContext context{CrossingContext::kOpenSpace};
  std::vector<Crosswalk> crosswalks;
  std::vector<Corridor> corridors;
  std::vector<StaticObstacle> static_obstacles;
};

}  // namespace ra
