#pragma once
#include <string>
#include <vector>
namespace tas {
bool read_sysfs_temperatures(const std::string& path, std::vector<double>& temperatures_c);
}
