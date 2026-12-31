#include <fstream>
#include <string>
#include <utility>
#include <vector>
#include "sysfs_reader.hpp"
#if defined(__linux__)
namespace tas {
bool read_sysfs_temperatures(const std::string& path,std::vector<double>& out){
 std::ifstream in(path);
 if(!in)return false;
 std::vector<double> values; double value=0;
 while(in>>value){if(value>1000.0)value/=1000.0;values.push_back(value);}
 if(values.empty())return false;
 out=std::move(values);
 return true;
}
}
#else
namespace tas {
bool read_sysfs_temperatures(const std::string&,std::vector<double>&){return false;}
}
#endif
