#pragma once
#include <cstddef>
#include <vector>

namespace tas {
struct ThermalConfig {
  double ambient_c{25.0}; double resistance_c_per_w{1.8}; double capacitance_j_per_c{12.0};
  double coupling{0.12}; double throttle_c{82.0}; double step_ms{10.0};
  std::size_t cores{4}; bool rk4{true};
};
class ThermalModel {
 public:
  explicit ThermalModel(ThermalConfig config);
  void advance(const std::vector<double>& power_w);
  const std::vector<double>& temperatures() const noexcept;
  double peak() const noexcept;
  bool throttling() const noexcept;
  std::size_t cores() const noexcept;
 private:
  std::vector<double> derivative(const std::vector<double>& temp, const std::vector<double>& power) const;
  ThermalConfig config_; std::vector<double> temperature_; bool throttling_{false};
};
}
