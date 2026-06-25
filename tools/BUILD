py_binary(
    name = "visualize",
    srcs = ["visualize.py"],
    main = "visualize.py",
    data = ["//scenarios:all_scenarios"],
)

py_binary(
    name = "benchmark_chart",
    srcs = ["benchmark_chart.py"],
    main = "benchmark_chart.py",
)

py_test(
    name = "visualizer_test",
    srcs = ["visualizer_test.py"],
    data = ["//scenarios:all_scenarios"],
)
