#include "Device.h"

Device::Device(int id, const std::string& name, const std::string& roomName)
    : id_(id), name_(name), roomName_(roomName), powerOn_(false) {}

Device::~Device() = default;

int Device::getId() const {
    return id_;
}

std::string Device::getName() const {
    return name_;
}

std::string Device::getRoomName() const {
    return roomName_;
}

bool Device::isOn() const {
    return powerOn_;
}

void Device::setStatus(bool on) {
    setPowerState(on);
}

void Device::setPowerState(bool on) {
    powerOn_ = on;
}
