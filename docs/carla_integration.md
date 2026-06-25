# CARLA Integration

The CARLA adapter flips the Y axis and yaw sign to move between CARLA's left-handed map coordinates and ReactiveAgents' right-handed 2D coordinates.

Each CARLA tick should:

1. Read ego transform and velocity.
2. Convert walker and cyclist actors into `AgentState`.
3. Call `AgentRegistry.updateAll`.
4. Apply updated velocities back to CARLA actors.
