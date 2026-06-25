"""CARLA integration sketch for ReactiveAgents.

This script intentionally avoids importing CARLA at module import time so it can
live in the repository without requiring the simulator on every developer box.
"""

import math


def carla_to_ra_pose(carla_transform, ra):
    return ra.Pose2D(
        x=carla_transform.location.x,
        y=-carla_transform.location.y,
        yaw=-math.radians(carla_transform.rotation.yaw),
    )


def tick(world, registry, ego_actor, scene, ra):
    ego = ra.EgoState()
    ego.pose = carla_to_ra_pose(ego_actor.get_transform(), ra)
    velocity = ego_actor.get_velocity()
    ego.velocity = ra.Velocity2D(vx=velocity.x, vy=-velocity.y)
    return registry.update_all(ego, scene, dt=world.get_settings().fixed_delta_seconds or 0.05)
