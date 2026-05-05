#include "Fan.h"

Fan::Fan(int id, const std::string& name, const std::string& roomName, int speed)
    : Device(id, name, roomName), speed_(speed) {}

std::string Fan::getType() const {
    return "Fan";
}

void Fan::turnOn() {
    setPowerState(true);
}

void Fan::turnOff() {
    setPowerState(false);
}

int Fan::getPowerUsageWatts() const {
    return isOn() ? 20 + (speed_ * 5) : 0;
}

std::string Fan::showStatus() const {
    return isOn() ? "ON (Speed " + std::to_string(speed_) + ")" : "OFF";
}

int Fan::getSpeed() const {
    return speed_;
}

void Fan::setSpeed(int speed) {
    speed_ = speed;
}
