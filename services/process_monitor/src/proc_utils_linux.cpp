#include "proc_utils.h"
#include <dirent.h>
#include <cstring>
#include <fstream>
#include <iostream>

namespace proc_utils {

static std::string read_cmdline_from_pid(const std::string& pid) {
    std::string path = "/proc/" + pid + "/comm";
    std::ifstream in(path);
    if (!in) return {};
    std::string line;
    std::getline(in, line);
    return line;
}

bool is_process_running_by_name(const std::string& name) {
    DIR* dir = opendir("/proc");
    if (!dir) return false;
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        if (entry->d_type != DT_DIR) continue;
        const char* dname = entry->d_name;
        // skip non-numeric entries
        bool all_digits = true;
        for (size_t i = 0; dname[i]; ++i) {
            if (!isdigit(dname[i])) { all_digits = false; break; }
        }
        if (!all_digits) continue;
        std::string cmd = read_cmdline_from_pid(dname);
        if (!cmd.empty() && cmd == name) {
            closedir(dir);
            return true;
        }
    }
    closedir(dir);
    return false;
}

} // namespace proc_utils
