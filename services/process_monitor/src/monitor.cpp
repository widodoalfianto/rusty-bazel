#include "monitor.h"
#include <thread>
#include <map>
#include <mutex>
#include <iostream>
#include <chrono>

Monitor::Monitor(const std::vector<MonitoredProcess>& procs,
                 CheckFn checker,
                 RestartFn restarter)
    : procs_(procs), checker_(checker), restarter_(restarter) {}

Monitor::~Monitor() {
    stop();
}

void Monitor::start() {
    bool expected = false;
    if (!running_.compare_exchange_strong(expected, true)) return;
    worker_ = std::thread(&Monitor::run_loop, this);
}

void Monitor::stop() {
    bool expected = true;
    if (!running_.compare_exchange_strong(expected, false)) return;
    if (worker_.joinable()) worker_.join();
}

void Monitor::run_loop() {
    while (running_) {
        for (const auto& p : procs_) {
            bool alive = false;
            try {
                alive = checker_(p.check_value);
            } catch (const std::exception& e) {
                std::cerr << "checker exception for " << p.name << ": " << e.what() << std::endl;
            }

            if (!alive) {
                std::cerr << "[" << p.name << "] not running; attempting restart: " << p.restart_cmd << std::endl;
                bool ok = false;
                try {
                    ok = restarter_(p.restart_cmd);
                } catch (const std::exception& e) {
                    std::cerr << "restarter exception: " << e.what() << std::endl;
                }

                if (ok) {
                    std::cerr << "[" << p.name << "] restart succeeded\n";
                    std::lock_guard<std::mutex> lock(counts_mtx_);
                    restart_counts_[p.name] += 1;
                } else {
                    std::cerr << "[" << p.name << "] restart failed\n";
                }
            }
            // sleep for the process-specific interval to avoid hammering
            std::this_thread::sleep_for(std::chrono::seconds(p.check_interval_secs));
        }
    }
}

int Monitor::get_restart_count(const std::string& name) const {
    std::lock_guard<std::mutex> lock(counts_mtx_);
    auto it = restart_counts_.find(name);
    return it == restart_counts_.end() ? 0 : it->second;
}
