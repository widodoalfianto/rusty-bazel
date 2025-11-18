#pragma once
#include <string>

namespace proc_utils {

// Check whether a process with the given name exists (Linux /proc)
bool is_process_running_by_name(const std::string& name);

}
