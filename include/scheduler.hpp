#pragma once
#include "thermal_model.hpp"
#include "workload.hpp"
#include <cstddef>
#include <string>
#include <vector>

namespace tas {
struct ScheduleConfig { std::string policy{"load-balanced"}; double migration_penalty{4.0}; double hysteresis_c{3.0}; bool micro_pause{true}; };
struct Decision { std::size_t core{}; double pause_ms{}; };
class Scheduler {
 public: virtual ~Scheduler() = default; virtual Decision choose(const Task& task, const std::vector<double>& queued_ms, const ThermalModel& thermal, std::size_t previous) = 0;
};
class BaselineScheduler final : public Scheduler {
 public: explicit BaselineScheduler(std::string policy); Decision choose(const Task&, const std::vector<double>&, const ThermalModel&, std::size_t) override;
 private: std::string policy_; std::size_t cursor_{0};
};
class ThermalScheduler final : public Scheduler {
 public: explicit ThermalScheduler(ScheduleConfig config); Decision choose(const Task&, const std::vector<double>&, const ThermalModel&, std::size_t) override;
 private: ScheduleConfig config_;
};
}
