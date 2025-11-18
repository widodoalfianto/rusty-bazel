#pragma once
#include <string>
#include <vector>
#include <functional>
#include <chrono>
#include <atomic>

struct MonitoredProcess {
    std::string name;             // human name
    std::string check_value;      // e.g., process name or pidfile path
    std::string restart_cmd;      // command to run to restart
    int check_interval_secs = 5;  // how often to check
};

class Monitor {
public:
    // check_fn: returns true if running
    // restart_fn: invoked to restart the target; return true if successful
    using CheckFn = std::function<bool(const std::string& check_value)>;
    using RestartFn = std::function<bool(const std::string& restart_cmd)>;

    Monitor(const std::vector<MonitoredProcess>& procs,
            CheckFn checker,
            RestartFn restarter);
    ~Monitor();

    // start monitoring in background thread
    void start();
    // stop monitoring
    void stop();

    // visible for tests: how many restarts performed for a name
    int get_restart_count(const std::string& name) const;

private:
    void run_loop();

    std::vector<MonitoredProcess> procs_;
    CheckFn checker_;
    RestartFn restarter_;
    std::atomic<bool> running_{false};
    std::thread worker_;
    mutable std::mutex counts_mtx_;
    std::map<std::string, int> restart_counts_;
};
