#include "monitor.h"
#include <gtest/gtest.h>
#include <atomic>
#include <thread>
#include <chrono>

// fake process status, restarts count
TEST(MonitorTest, RestartCalledWhenNotRunning) {
    MonitoredProcess p;
    p.name = "dummy";
    p.check_value = "dummy";
    p.restart_cmd = "restart-dummy";
    p.check_interval_secs = 1;

    std::atomic<bool> was_restarted(false);

    // checker: simulate process not running initially, then running after restart
    int call_count = 0;
    Monitor::CheckFn checker = [&](const std::string& cv)->bool {
        // first call: not running. After restarter has been called, we will return true.
        return call_count > 0;
    };

    Monitor::RestartFn restarter = [&](const std::string& cmd)->bool {
        was_restarted = true;
        ++call_count;
        return true;
    };

    Monitor monitor({p}, checker, restarter);
    monitor.start();
    // give the monitor some time to detect and restart
    std::this_thread::sleep_for(std::chrono::seconds(3));
    monitor.stop();

    EXPECT_TRUE(was_restarted.load());
    EXPECT_GE(monitor.get_restart_count("dummy"), 1);
}
