#include "thermal_model.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace tas {
ThermalModel::ThermalModel(ThermalConfig config) : config_(config), temperature_(config.cores, config.ambient_c) {
 if (config_.cores == 0 || config_.step_ms <= 0 || config_.capacitance_j_per_c <= 0 || config_.resistance_c_per_w <= 0 || config_.coupling < 0 || config_.coupling >= 0.5) throw std::invalid_argument("invalid thermal configuration");
}
std::vector<double> ThermalModel::derivative(const std::vector<double>& temp, const std::vector<double>& power) const {
 std::vector<double> out(config_.cores);
 for (std::size_t i=0;i<config_.cores;++i) {
  double net=power[i]-(temp[i]-config_.ambient_c)/config_.resistance_c_per_w;
  for (std::size_t j=0;j<config_.cores;++j) if(i!=j) net += config_.coupling*(temp[j]-temp[i])/config_.resistance_c_per_w;
  out[i]=net/config_.capacitance_j_per_c;
 }
 return out;
}
void ThermalModel::advance(const std::vector<double>& power) {
 if(power.size()!=config_.cores) throw std::invalid_argument("power vector size does not match core count");
 for(double p:power) if(!std::isfinite(p)||p<0) throw std::invalid_argument("power must be finite and non-negative");
 const double h=config_.step_ms/1000.0;
 if(config_.rk4) {
  const auto k1=derivative(temperature_,power); std::vector<double> tmp(config_.cores);
  for(std::size_t i=0;i<config_.cores;++i) tmp[i]=temperature_[i]+h*k1[i]/2;
  const auto k2=derivative(tmp,power); for(std::size_t i=0;i<config_.cores;++i) tmp[i]=temperature_[i]+h*k2[i]/2;
  const auto k3=derivative(tmp,power); for(std::size_t i=0;i<config_.cores;++i) tmp[i]=temperature_[i]+h*k3[i];
  const auto k4=derivative(tmp,power); for(std::size_t i=0;i<config_.cores;++i) temperature_[i]+=h*(k1[i]+2*k2[i]+2*k3[i]+k4[i])/6;
 } else { const auto d=derivative(temperature_,power); for(std::size_t i=0;i<config_.cores;++i) temperature_[i]+=h*d[i]; }
 throttling_=peak()>=config_.throttle_c;
}
const std::vector<double>& ThermalModel::temperatures() const noexcept{return temperature_;}
double ThermalModel::peak() const noexcept{return *std::max_element(temperature_.begin(),temperature_.end());}
bool ThermalModel::throttling() const noexcept{return throttling_;}
std::size_t ThermalModel::cores() const noexcept{return config_.cores;}
}
