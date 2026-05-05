#include "Light.h"

Light::Light(int id, const std::string& name, const std::string& roomName, int brightness)
    : Device(id, name, roomName), brightness_(brightness) {}

std::string Light::getType() const {
    return "Light";
}

void Light::turnOn() {
    setPowerState(true);
}

void Light::turnOff() {
    setPowerState(false);
}

int Light::getPowerUsageWatts() const {
    return isOn() ? 10 + brightness_ : 0;
}

std::string Light::showStatus() const {
    return isOn() ? "ON (Brightness " + std::to_string(brightness_) + ")" : "OFF";
}

int Light::getBrightness() const {
    return brightness_;
}

void Light::setBrightness(int level) {
    brightness_ = level;
}
