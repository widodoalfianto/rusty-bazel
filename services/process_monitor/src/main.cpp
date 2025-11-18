#include "monitor.h"
#include "proc_utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <signal.h>

// very small config parser: each non-empty, non-# line:
// name|check_value|restart_cmd|interval_seconds
std::vector<MonitoredProcess> load_config(const std::string& path) {
    std::vector<MonitoredProcess> out;
    std::ifstream in(path);
    if (!in) {
        std::cerr << "Cannot open config: " << path << "\n";
        return out;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        if (line[0] == '#') continue;
        std::istringstream ss(line);
        std::string name, check_value, restart_cmd, interval_str;
        if (!std::getline(ss, name, '|')) continue;
        if (!std::getline(ss, check_value, '|')) continue;
        if (!std::getline(ss, restart_cmd, '|')) continue;
        if (!std::getline(ss, interval_str)) interval_str = "5";
        MonitoredProcess p;
        p.name = name;
        p.check_value = check_value;
        p.restart_cmd = restart_cmd;
        try { p.check_interval_secs = std::stoi(interval_str); } catch(...) { p.check_interval_secs = 5; }
        out.push_back(p);
    }
    return out;
}

static Monitor* global_monitor = nullptr;

void handle_sigterm(int) {
    if (global_monitor) global_monitor->stop();
    exit(0);
}

int main(int argc, char** argv) {
    std::string conf = "/etc/rusty-bazel/monitor.conf";
    if (argc > 1) conf = argv[1];
    auto procs = load_config(conf);
    if (procs.empty()) {
        std::cerr << "No processes to monitor. Exiting.\n";
        return 1;
    }

    Monitor::CheckFn checker = [](const std::string& v){
        return proc_utils::is_process_running_by_name(v);
    };

    Monitor::RestartFn restarter = [](const std::string& cmd){
        int rc = system(cmd.c_str());
        return rc == 0;
    };

    Monitor monitor(procs, checker, restarter);
    global_monitor = &monitor;

    signal(SIGTERM, handle_sigterm);
    signal(SIGINT, handle_sigterm);

    monitor.start();

    // run forever (monitor thread will do the work)
    while (true) std::this_thread::sleep_for(std::chrono::seconds(60));

    return 0;
}
