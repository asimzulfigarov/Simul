cc_test(
    name = "crosswalk_scenario_test",
    srcs = ["crosswalk_scenario_test.cpp"],
    data = [
        "//scenarios:crosswalk_yield.json",
        "//scenarios:crosswalk_yield_ego_slows.json",
    ],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "corridor_scenario_test",
    srcs = ["corridor_scenario_test.cpp"],
    data = ["//scenarios:narrow_corridor.json"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "multi_agent_test",
    srcs = ["multi_agent_test.cpp"],
    data = ["//scenarios:multi_pedestrian_intersection.json"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "full_simulation_test",
    srcs = ["full_simulation_test.cpp"],
    data = [
        "//scenarios:crosswalk_yield.json",
        "//scenarios:crosswalk_yield_ego_slows.json",
        "//scenarios:narrow_corridor.json",
        "//scenarios:cyclist_overtake.json",
        "//scenarios:multi_pedestrian_intersection.json",
    ],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
)

cc_test(
    name = "demo_runner_test",
    srcs = ["demo_runner_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
    data = ["//scenarios:all_scenarios"],
)

cc_test(
    name = "baseline_comparison_test",
    srcs = ["baseline_comparison_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
    data = ["//scenarios:all_scenarios"],
)

cc_test(
    name = "latency_test",
    srcs = ["latency_test.cpp"],
    deps = ["//:reactive_agents", "@googletest//:gtest_main"],
    data = ["//scenarios:all_scenarios"],
)

test_suite(
    name = "all_integration_tests",
    tests = [
        ":crosswalk_scenario_test",
        ":corridor_scenario_test",
        ":multi_agent_test",
        ":full_simulation_test",
        ":demo_runner_test",
        ":baseline_comparison_test",
        ":latency_test",
    ],
)
