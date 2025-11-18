SUMMARY = "Rusty Bazel Process Monitor"
LICENSE = "MIT"
SRC_URI = "git://github.com/YOUR_USERNAME/rusty-bazel.git;branch=main"

S = "${WORKDIR}/git/services/process_monitor"

inherit systemd

do_compile() {
    # For Yocto build environment you might need to setup Bazel bootstrap or call a simpler Make/CMake wrapper.
    # This placeholder assumes bazel is available in build environment.
    bazel build //services/process_monitor:process_monitor
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${S}/bazel-bin/services/process_monitor/process_monitor ${D}${bindir}/process_monitor
    # install service file
    install -d ${D}${systemd_unitdir}
    install -m 0644 ${S}/../../packaging/systemd/rusty-bazel-monitor.service ${D}${systemd_unitdir}/process-monitor.service
}

SYSTEMD_SERVICE_${PN} = "process-monitor.service"
