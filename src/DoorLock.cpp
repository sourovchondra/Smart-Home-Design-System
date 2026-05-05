#include "DoorLock.h"

DoorLock::DoorLock(int id, const std::string& name, const std::string& roomName)
    : Device(id, name, roomName), locked_(true) {}

std::string DoorLock::getType() const {
    return "DoorLock";
}

void DoorLock::turnOn() {
    setPowerState(true);
}

void DoorLock::turnOff() {
    setPowerState(false);
}

int DoorLock::getPowerUsageWatts() const {
    return 0;
}

std::string DoorLock::showStatus() const {
    return locked_ ? "LOCKED" : "UNLOCKED";
}

bool DoorLock::isLocked() const {
    return locked_;
}

void DoorLock::lock() {
    locked_ = true;
}

void DoorLock::unlock() {
    locked_ = false;
}
