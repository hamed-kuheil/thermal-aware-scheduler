#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace tas {
struct Task { std::size_t id{}; double work_ms{}; double power_w{}; double deadline_ms{}; };
struct Trace { std::string name; std::size_t cores{4}; double step_ms{10.0}; std::vector<Task> tasks; };
Trace load_trace(const std::string& path);
}
