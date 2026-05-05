#include "Camera.h"

Camera::Camera(int id, const std::string& name, const std::string& roomName, bool recording)
    : Device(id, name, roomName), recording_(recording) {}

std::string Camera::getType() const {
    return "Camera";
}

void Camera::turnOn() {
    setPowerState(true);
}

void Camera::turnOff() {
    setPowerState(false);
}

int Camera::getPowerUsageWatts() const {
    return isOn() ? 15 : 0;
}

std::string Camera::showStatus() const {
    if (!isOn()) {
        return "OFF";
    }
    return recording_ ? "ON (Recording)" : "ON (Idle)";
}

bool Camera::isRecording() const {
    return recording_;
}

void Camera::setRecording(bool recording) {
    recording_ = recording;
}
