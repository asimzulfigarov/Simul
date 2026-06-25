cc_test(
    name = "ego_observer_test",
    srcs = ["ego_observer_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "social_force_model_test",
    srcs = ["social_force_model_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "pedestrian_behavior_test",
    srcs = ["pedestrian_behavior_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "cyclist_behavior_test",
    srcs = ["cyclist_behavior_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "trajectory_test",
    srcs = ["trajectory_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "agent_registry_test",
    srcs = ["agent_registry_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "simulation_log_test",
    srcs = ["simulation_log_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
    data = ["//scenarios:all_scenarios"],
)

cc_test(
    name = "scenario_validation_test",
    srcs = ["scenario_validation_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
    data = ["//scenarios:all_scenarios"],
)

test_suite(
    name = "all_unit_tests",
    tests = [
        ":ego_observer_test",
        ":social_force_model_test",
        ":pedestrian_behavior_test",
        ":cyclist_behavior_test",
        ":trajectory_test",
        ":agent_registry_test",
        ":simulation_log_test",
        ":scenario_validation_test",
    ],
)
