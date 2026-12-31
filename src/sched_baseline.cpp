#include "scheduler.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
namespace tas {
BaselineScheduler::BaselineScheduler(std::string policy):policy_(std::move(policy)){if(policy_!="round-robin"&&policy_!="load-balanced")throw std::invalid_argument("baseline policy must be round-robin or load-balanced");}
Decision BaselineScheduler::choose(const Task&,const std::vector<double>& q,const ThermalModel&,std::size_t){
 if(q.empty()) throw std::invalid_argument("scheduler requires at least one core");
 if(policy_=="round-robin"){const auto c=cursor_++%q.size();return {c,0};}
 return {static_cast<std::size_t>(std::distance(q.begin(),std::min_element(q.begin(),q.end()))),0};
}
}
