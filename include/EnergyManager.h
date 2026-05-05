#ifndef SMART_HOME_ENERGY_MANAGER_H
#define SMART_HOME_ENERGY_MANAGER_H

#include <string>
#include <utility>
#include <vector>

#include "Device.h"

class EnergyManager {
public:
    std::vector<std::pair<std::string, int>> trackDeviceUsage(const std::vector<Device*>& devices) const;
    int calculateTotalWatts(const std::vector<Device*>& devices) const;
    std::vector<std::string> suggestOptimizations(const std::vector<Device*>& devices) const;
};

#endif
