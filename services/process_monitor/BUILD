cc_library(
    name = "monitor_lib",
    srcs = [
        "src/monitor.cpp",
        "src/proc_utils_linux.cpp",
    ],
    hdrs = ["include/monitor.h", "include/proc_utils.h"],
    visibility = ["//visibility:public"],
)

cc_binary(
    name = "process_monitor",
    srcs = ["src/main.cpp"],
    deps = [":monitor_lib"],
)
