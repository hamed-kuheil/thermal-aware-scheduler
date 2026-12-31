#include "thermal_model.hpp"
#include <stdexcept>
int main(){tas::ThermalConfig c;c.cores=2;c.step_ms=10;tas::ThermalModel m(c);if(m.peak()!=25.0)return 1;m.advance({20,0});if(m.temperatures()[0]<=25.0||m.temperatures()[1]<25.0)return 2;bool threw=false;try{m.advance({1});}catch(const std::invalid_argument&){threw=true;}if(!threw)return 3;return 0;}
