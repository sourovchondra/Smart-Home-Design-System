#include "AC.h"

AC::AC(int id, const std::string& name, const std::string& roomName, int targetTempC)
    : Device(id, name, roomName), targetTempC_(targetTempC) {}

std::string AC::getType() const {
    return "AC";
}

void AC::turnOn() {
    setPowerState(true);
}

void AC::turnOff() {
    setPowerState(false);
}

int AC::getPowerUsageWatts() const {
    return isOn() ? 900 : 0;
}

std::string AC::showStatus() const {
    return isOn() ? "ON (Target " + std::to_string(targetTempC_) + "C)" : "OFF";
}

int AC::getTargetTempC() const {
    return targetTempC_;
}

void AC::setTargetTempC(int tempC) {
    targetTempC_ = tempC;
}
