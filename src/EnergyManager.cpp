#include "EnergyManager.h"

#include <algorithm>
#include <random>

std::vector<std::pair<std::string, int>> EnergyManager::trackDeviceUsage(
    const std::vector<Device*>& devices) const {
    std::vector<std::pair<std::string, int>> usage;
    usage.reserve(devices.size());

    static thread_local std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> noise(-5, 5);

    for (const auto* device : devices) {
        if (!device) {
            continue;
        }
        int base = device->getPowerUsageWatts();
        int simulated = std::max(0, base + noise(rng));
        usage.push_back({device->getName(), simulated});
    }

    return usage;
}

int EnergyManager::calculateTotalWatts(const std::vector<Device*>& devices) const {
    int total = 0;
    for (const auto& device : devices) {
        if (device) {
            total += device->getPowerUsageWatts();
        }
    }
    return total;
}

std::vector<std::string> EnergyManager::suggestOptimizations(const std::vector<Device*>& devices) const {
    std::vector<std::string> suggestions;
    for (const auto* device : devices) {
        if (!device || !device->isOn()) {
            continue;
        }

        if (device->getPowerUsageWatts() >= 500) {
            suggestions.push_back("Consider scheduling " + device->getName() + " to off-peak hours.");
        } else {
            suggestions.push_back("Turn off " + device->getName() + " when not needed.");
        }
    }
    return suggestions;
}
