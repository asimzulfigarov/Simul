#!/usr/bin/env python3
"""
ReactiveAgents to CARLA bridge.

Connects ReactiveAgents Python bindings to a CARLA world and replaces native
walker control with ReactiveAgents behavior for scenario-driven demos.
"""

import json
import math
from pathlib import Path
from typing import Any, Dict, List, Tuple


def carla_location_to_ra(loc: Any) -> Tuple[float, float]:
    return loc.x, -loc.y


def carla_rotation_to_ra_yaw(rot: Any) -> float:
    return -math.radians(rot.yaw)


def ra_velocity_to_carla_control(vx: float, vy: float) -> Any:
    import carla

    control = carla.WalkerControl()
    speed = math.hypot(vx, vy)
    control.speed = speed
    if speed > 0.01:
        yaw_ra = math.atan2(vy, vx)
        control.direction = carla.Vector3D(x=math.cos(yaw_ra), y=-math.sin(yaw_ra), z=0.0)
    return control


class CarlaBridge:
    """Connects ReactiveAgents Python bindings to CARLA simulator."""

    def __init__(self, carla_world: Any, scenario_path: str):
        self.world = carla_world
        self.scenario_path = Path(scenario_path)
        self.scenario: Dict[str, Any] = {}
        self.walkers: List[Any] = []
        self.ego_vehicle: Any = None
        self.registry: Any = None
        self.scene: Any = None
        import reactive_agents as ra

        self.ra = ra

    def setup(self) -> None:
        import carla

        self.scenario = json.loads(self.scenario_path.read_text(encoding="utf-8"))
        blueprint_library = self.world.get_blueprint_library()
        walker_bp = blueprint_library.filter("walker.pedestrian.*")[0]
        self.registry = self.ra.AgentRegistry(self.ra.BehaviorConfig())
        self.scene = self.ra.SceneContext()

        for crosswalk in self.scenario.get("scene", {}).get("crosswalks", []):
            center = crosswalk["center"]
            self.scene.crosswalks.append(
                self.ra.Crosswalk(
                    center=self.ra.Position2D(x=center["x"], y=center["y"]),
                    width=crosswalk.get("width", 4.0),
                    length=crosswalk.get("length", 6.0),
                    heading=crosswalk.get("heading", 1.5708),
                )
            )

        for agent in self.scenario.get("agents", []):
            pose = agent["initial_pose"]
            transform = carla.Transform(carla.Location(x=pose["x"], y=-pose["y"], z=0.8))
            walker = self.world.spawn_actor(walker_bp, transform)
            self.walkers.append(walker)
            state = self.ra.AgentState()
            state.id = int(agent["id"])
            state.pose = self.ra.Pose2D(x=pose["x"], y=pose["y"], yaw=pose.get("yaw", 0.0))
            vel = agent.get("initial_velocity", {})
            state.velocity = self.ra.Velocity2D(vx=vel.get("vx", 0.0), vy=vel.get("vy", 0.0))
            goal = agent.get("goal", {})
            state.goal = self.ra.Position2D(x=goal.get("x", 0.0), y=goal.get("y", 0.0))
            self.registry.add_agent(self.ra.AgentType.kPedestrian, state)

    def tick(self, dt: float = 0.05) -> Any:
        if self.ego_vehicle is None:
            vehicles = self.world.get_actors().filter("vehicle.*")
            self.ego_vehicle = vehicles[0] if vehicles else None
        ego = self.ra.EgoState()
        if self.ego_vehicle is not None:
            transform = self.ego_vehicle.get_transform()
            x, y = carla_location_to_ra(transform.location)
            ego.pose = self.ra.Pose2D(x=x, y=y, yaw=carla_rotation_to_ra_yaw(transform.rotation))
            velocity = self.ego_vehicle.get_velocity()
            ego.velocity = self.ra.Velocity2D(vx=velocity.x, vy=-velocity.y)
        states = self.registry.update_all(ego, self.scene, dt)
        for walker, agent_state in zip(self.walkers, states.values()):
            walker.apply_control(ra_velocity_to_carla_control(agent_state.velocity.vx, agent_state.velocity.vy))
        return states

    def teardown(self) -> None:
        for actor in self.walkers:
            actor.destroy()
        self.walkers.clear()
