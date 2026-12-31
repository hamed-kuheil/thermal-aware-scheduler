#include "metrics.hpp"
#include "scheduler.hpp"
#include "thermal_model.hpp"
#include "workload.hpp"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace tas {
static double number(const std::string& s,const std::string& key,double fallback){std::regex re("\\\""+key+"\\\"\\s*:\\s*(-?[0-9]+(?:\\.[0-9]+)?)");std::smatch m;return std::regex_search(s,m,re)?std::stod(m[1].str()):fallback;}
Trace load_trace(const std::string& path){std::ifstream in(path);if(!in)throw std::runtime_error("cannot open trace: "+path);std::ostringstream ss;ss<<in.rdbuf();const auto text=ss.str();Trace t;t.name=std::filesystem::path(path).stem().string();t.cores=static_cast<std::size_t>(number(text,"cores",4));t.step_ms=number(text,"step_ms",10);const auto repeat=static_cast<std::size_t>(number(text,"repeat",1));std::regex task_re("\\{[^{}]*\\}");std::vector<Task> pattern;for(std::sregex_iterator it(text.begin(),text.end(),task_re),end;it!=end;++it){const auto obj=it->str();if(obj.find("work_ms")==std::string::npos)continue;pattern.push_back({0,number(obj,"work_ms",10),number(obj,"power_w",8),number(obj,"deadline_ms",100)});}for(std::size_t cycle=0;cycle<repeat;++cycle)for(const auto& task:pattern)t.tasks.push_back({t.tasks.size(),task.work_ms,task.power_w,task.deadline_ms});if(t.cores==0||t.tasks.empty())throw std::runtime_error("trace must contain positive cores and at least one task");return t;}
}
static void usage(){std::cout<<"thermal-scheduler --mode baseline|thermal --trace FILE --policy round-robin|load-balanced|thermal --out-dir DIR --seed N\n";}
int main(int argc,char** argv){try{
 std::string mode="thermal",trace="traces/burst_mixed.json",policy="thermal",out="results";std::size_t seed=1;
 for(int i=1;i<argc;++i){const std::string a=argv[i];if(a=="--help"||a=="-h"){usage();return 0;}if(i+1>=argc)throw std::runtime_error("missing value for "+a);const std::string v=argv[++i];if(a=="--mode")mode=v;else if(a=="--trace")trace=v;else if(a=="--policy")policy=v;else if(a=="--out-dir")out=v;else if(a=="--seed")seed=static_cast<std::size_t>(std::stoul(v));else throw std::runtime_error("unknown argument: "+a);}
 if(mode!="baseline"&&mode!="thermal")throw std::runtime_error("mode must be baseline or thermal");
 if(mode=="thermal"&&policy!="thermal")throw std::runtime_error("thermal mode requires --policy thermal");
 if(mode=="baseline"&&policy!="round-robin"&&policy!="load-balanced")throw std::runtime_error("baseline policy must be round-robin or load-balanced");
 const auto w=tas::load_trace(trace);
 tas::ThermalConfig tc;tc.cores=w.cores;tc.step_ms=w.step_ms;tas::ThermalModel thermal(tc);
 tas::ScheduleConfig sc;sc.policy=policy;std::unique_ptr<tas::Scheduler> sched;
 if(mode=="baseline")sched=std::make_unique<tas::BaselineScheduler>(policy);
 else sched=std::make_unique<tas::ThermalScheduler>(sc);
 std::vector<double> queued(w.cores,0),latencies;std::size_t migrations=0,throttles=0,previous=0;double energy=0;tas::Result r;r.trace=w.name;r.mode=mode;r.policy=policy;r.seed=seed;r.cores=w.cores;r.tasks=w.tasks.size();
 for(const auto& task:w.tasks){const auto d=sched->choose(task,queued,thermal,previous);if(task.id>0&&d.core!=previous)++migrations;previous=d.core;const double latency=queued[d.core]+task.work_ms+d.pause_ms;queued[d.core]+=task.work_ms+d.pause_ms;latencies.push_back(latency);if(latency>task.deadline_ms)++r.deadline_misses;const double fraction=std::min(1.0,task.work_ms/w.step_ms);std::vector<double> power(w.cores,0);power[d.core]=task.power_w*fraction;energy+=power[d.core]*w.step_ms/1000.0;thermal.advance(power);if(thermal.throttling())++throttles;r.temperature_history.push_back(thermal.temperatures());}
 r.peak_temp_c=thermal.peak();r.throttle_events=throttles;r.energy_proxy_j=energy;r.migrations=migrations;r.p50_latency_ms=tas::percentile(latencies,50);r.p95_latency_ms=tas::percentile(latencies,95);r.p99_latency_ms=tas::percentile(latencies,99);tas::write_results(out,r);std::cout<<"wrote "<<out<<"/results.csv and results.json\n";return 0;
 }catch(const std::exception& e){std::cerr<<"error: "<<e.what()<<'\n';return 2;}}
