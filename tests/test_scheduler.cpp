#include "metrics.hpp"
#include "scheduler.hpp"
int main(){tas::ThermalConfig c;c.cores=2;tas::ThermalModel m(c);tas::Task t{0,10,8,100};tas::BaselineScheduler rr("round-robin");if(rr.choose(t,{0,0},m,0).core!=0)return 1;if(rr.choose(t,{0,0},m,0).core!=1)return 2;tas::ThermalScheduler ts({});const auto d=ts.choose(t,{0,0},m,0);if(d.core>=2||d.pause_ms<0)return 3;if(tas::percentile({1,2,3,4},50)!=2.5)return 4;return 0;}
