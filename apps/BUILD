cc_binary(
    name = "demo_runner",
    srcs = ["demo_runner.cpp"],
    deps = [
        "//:reactive_agents",
        "@nlohmann_json//:json",
    ],
    data = ["//scenarios:all_scenarios"],
)

cc_binary(
    name = "benchmark_comparison",
    srcs = ["benchmark_comparison.cpp"],
    deps = [
        "//:reactive_agents",
    ],
    data = ["//scenarios:all_scenarios"],
)
