#include "scheduler.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
namespace tas {
ThermalScheduler::ThermalScheduler(ScheduleConfig config):config_(std::move(config)){if(config_.hysteresis_c<0||config_.migration_penalty<0)throw std::invalid_argument("scheduler penalties must be non-negative");}
Decision ThermalScheduler::choose(const Task& task,const std::vector<double>& queued,const ThermalModel& thermal,std::size_t previous){
 if(queued.empty()||queued.size()!=thermal.cores())throw std::invalid_argument("scheduler core count mismatch");
 const auto& temps=thermal.temperatures(); double best=std::numeric_limits<double>::infinity(); std::size_t selected=0;
 for(std::size_t i=0;i<queued.size();++i){
  const double projected=temps[i]+task.power_w*task.work_ms/1000.0/12.0;
  double score=queued[i]+0.30*std::max(0.0,projected-45.0)+config_.migration_penalty*(i==previous?0.0:1.0);
  if(i!=previous&&temps[previous]-temps[i]<config_.hysteresis_c) score+=config_.migration_penalty*2.0;
  if(score<best){best=score;selected=i;}
 }
 double pause=0;
 if(config_.micro_pause&&temps[selected]>=72.0) pause=std::min(5.0,(temps[selected]-71.0)*0.5);
 return {selected,pause};
}
}
