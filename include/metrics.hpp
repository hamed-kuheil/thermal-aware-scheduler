#pragma once
#include "thermal_model.hpp"
#include <cstddef>
#include <string>
#include <vector>

namespace tas {
struct Result {
 std::string trace, mode, policy; std::size_t seed{}, cores{}, tasks{}, migrations{}, throttle_events{}, deadline_misses{};
 double peak_temp_c{}, energy_proxy_j{}, p50_latency_ms{}, p95_latency_ms{}, p99_latency_ms{};
 std::vector<std::vector<double>> temperature_history;
};
double percentile(std::vector<double> values, double p);
void write_results(const std::string& out_dir, const Result& result);
}
