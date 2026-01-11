cc_binary(
    name = "score_playground",
    srcs = [
        "assert_handler.h",
        "assert_handler.cpp",
        "service_skeleton.h",
        "service_skeleton.cpp",
        "datatypes.h",
        "main-skeleton.cpp",
    ],
    visibility = ["//visibility:public"],
    deps = [
        "@score_baselibs//score/language/futurecpp",
        "@score_baselibs//score/mw/log",
        "@score_communication//score/mw/com",
    ],
    data = ["etc/mw_com_config.json"],
)

cc_binary(
    name = "score_playground-proxy",
    srcs = [
        "assert_handler.h",
        "assert_handler.cpp",
        "service_proxy.h",
        "service_proxy.cpp",
        "datatypes.h",
        "main-proxy.cpp",
    ],
    visibility = ["//visibility:public"],
    deps = [
        "@score_baselibs//score/language/futurecpp",
        "@score_baselibs//score/mw/log",
        "@score_communication//score/mw/com",
    ],
    data = ["etc/mw_com_config.json"],
)