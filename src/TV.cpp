#include "TV.h"

TV::TV(int id, const std::string& name, const std::string& roomName, int channel)
    : Device(id, name, roomName), channel_(channel) {}

std::string TV::getType() const {
    return "TV";
}

void TV::turnOn() {
    setPowerState(true);
}

void TV::turnOff() {
    setPowerState(false);
}

int TV::getPowerUsageWatts() const {
    return isOn() ? 120 : 0;
}

std::string TV::showStatus() const {
    return isOn() ? "ON (Channel " + std::to_string(channel_) + ")" : "OFF";
}

int TV::getChannel() const {
    return channel_;
}

void TV::setChannel(int channel) {
    channel_ = channel;
}
