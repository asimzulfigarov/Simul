import reactive_agents as ra

config = ra.BehaviorConfig()
registry = ra.AgentRegistry(config)

pedestrian = ra.AgentState()
pedestrian.type = ra.AgentType.kPedestrian
pedestrian.pose = ra.Pose2D(x=0.0, y=-4.0, yaw=1.5708)
pedestrian.velocity = ra.Velocity2D(vx=0.0, vy=1.2)
pedestrian.goal = ra.Position2D(x=0.0, y=4.0)

ped_id = registry.add_agent(ra.AgentType.kPedestrian, pedestrian)
print("registered", ped_id)
