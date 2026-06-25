filegroup(
    name = "scenario_files",
    srcs = glob(["*.json"]),
    visibility = ["//visibility:public"],
)

filegroup(
    name = "all_scenarios",
    srcs = [
        "crosswalk_yield.json",
        "crosswalk_yield_ego_slows.json",
        "narrow_corridor.json",
        "cyclist_overtake.json",
        "multi_pedestrian_intersection.json",
        "crowded_intersection.json",
        "cyclist_narrow_pass.json",
    ],
    visibility = ["//visibility:public"],
)

exports_files(glob(["*.json"]))
