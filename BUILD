cc_library(
    name = "reactive_agents",
    srcs = glob(["src/**/*.cpp"]),
    hdrs = glob(["include/**/*.hpp"]),
    includes = ["include"],
    copts = select({
        "@bazel_tools//src/conditions:windows": ["/std:c++20"],
        "//conditions:default": ["-std=c++20"],
    }),
    deps = ["@nlohmann_json//:json"],
    visibility = ["//visibility:public"],
)

test_suite(
    name = "all_tests",
    tests = [
        "//tests/unit:all_unit_tests",
        "//tests/integration:all_integration_tests",
    ],
)
