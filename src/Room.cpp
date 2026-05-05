#include "Room.h"

#include <iostream>

Room::Room(const std::string& name) : name_(name) {}

Room::~Room() {
    for (auto* device : devices_) {
        delete device;
    }
}

std::string Room::getName() const {
    return name_;
}

void Room::addDevice(Device* device) {
    if (device) {
        devices_.push_back(device);
    }
}

void Room::removeDevice(int id) {
    for (auto it = devices_.begin(); it != devices_.end(); ++it) {
        if (*it && (*it)->getId() == id) {
            delete *it;
            devices_.erase(it);
            return;
        }
    }
}

void Room::displayDevices() const {
    std::cout << "Room: " << name_ << std::endl;
    for (const auto* device : devices_) {
        if (!device) {
            continue;
        }
        std::cout << "- " << device->getName() << " [" << device->getType()
                  << "] : " << device->showStatus() << std::endl;
    }
}

const std::vector<Device*>& Room::getDevices() const {
    return devices_;
}

Device* Room::findDeviceById(int id) const {
    for (auto* device : devices_) {
        if (device && device->getId() == id) {
            return device;
        }
    }
    return nullptr;
}
