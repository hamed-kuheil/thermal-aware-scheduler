#include "metrics.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
namespace tas {
double percentile(std::vector<double> values,double p){if(values.empty()||p<0||p>100)throw std::invalid_argument("percentile requires values and p in [0,100]");std::sort(values.begin(),values.end());const double at=(p/100.0)*static_cast<double>(values.size()-1);const auto lo=static_cast<std::size_t>(at);const auto hi=std::min(lo+1,values.size()-1);return values[lo]+(values[hi]-values[lo])*(at-static_cast<double>(lo));}
void write_results(const std::string& dir,const Result& r){
 std::filesystem::create_directories(dir); const auto csv=std::filesystem::path(dir)/"results.csv"; const auto json=std::filesystem::path(dir)/"results.json";
 const bool header=!std::filesystem::exists(csv)||std::filesystem::file_size(csv)==0; std::ofstream c(csv,std::ios::app); if(!c)throw std::runtime_error("cannot write CSV output");
 if(header)c<<"trace,mode,policy,seed,cores,tasks,peak_temp_c,throttle_events,energy_proxy_j,migrations,p50_latency_ms,p95_latency_ms,p99_latency_ms,deadline_misses\n";
 c<<std::setprecision(10)<<r.trace<<','<<r.mode<<','<<r.policy<<','<<r.seed<<','<<r.cores<<','<<r.tasks<<','<<r.peak_temp_c<<','<<r.throttle_events<<','<<r.energy_proxy_j<<','<<r.migrations<<','<<r.p50_latency_ms<<','<<r.p95_latency_ms<<','<<r.p99_latency_ms<<','<<r.deadline_misses<<'\n';
 std::ofstream j(json); if(!j)throw std::runtime_error("cannot write JSON output");
 j<<std::setprecision(10)<<"{\"trace\":\""<<r.trace<<"\",\"mode\":\""<<r.mode<<"\",\"policy\":\""<<r.policy<<"\",\"seed\":"<<r.seed<<",\"cores\":"<<r.cores<<",\"tasks\":"<<r.tasks<<",\"peak_temp_c\":"<<r.peak_temp_c<<",\"throttle_events\":"<<r.throttle_events<<",\"energy_proxy_j\":"<<r.energy_proxy_j<<",\"migrations\":"<<r.migrations<<",\"p50_latency_ms\":"<<r.p50_latency_ms<<",\"p95_latency_ms\":"<<r.p95_latency_ms<<",\"p99_latency_ms\":"<<r.p99_latency_ms<<",\"deadline_misses\":"<<r.deadline_misses<<",\"temperature_history\":[";
 for(std::size_t t=0;t<r.temperature_history.size();++t){if(t)j<<',';j<<'[';for(std::size_t k=0;k<r.temperature_history[t].size();++k){if(k)j<<',';j<<r.temperature_history[t][k];}j<<']';}j<<"]}\n";
}
}
