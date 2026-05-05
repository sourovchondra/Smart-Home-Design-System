#include "SmartHome.h"

#include "DoorLock.h"
#include "Light.h"
#include "TV.h"

SmartHome::SmartHome() = default;

bool SmartHome::addRoom(Room room, const User& user) {
    if (!user.canManageRooms()) {
        return false;
    }
    rooms_.push_back(std::move(room));
    return true;
}

void SmartHome::addUser(const std::shared_ptr<User>& user) {
    if (user) {
        users_.push_back(user);
    }
}

void SmartHome::displayRooms() const {
    for (const auto& room : rooms_) {
        room.displayDevices();
    }
}

Room* SmartHome::findRoom(const std::string& name) {
    for (auto& room : rooms_) {
        if (room.getName() == name) {
            return &room;
        }
    }
    return nullptr;
}

bool SmartHome::controlDevice(const std::string& roomName, int deviceId, bool turnOn, const User& user) {
    if (!user.canControlDevices()) {
        return false;
    }
    Room* room = findRoom(roomName);
    if (!room) {
        return false;
    }

    Device* device = room->findDeviceById(deviceId);
    if (!device) {
        return false;
    }

    if (turnOn) {
        device->turnOn();
        logger_.log("Device ON: " + device->getName() + " (" + roomName + ")");
    } else {
        device->turnOff();
        logger_.log("Device OFF: " + device->getName() + " (" + roomName + ")");
    }
    return true;
}

bool SmartHome::activateScene(SceneMode mode, const User& user) {
    if (!user.canControlDevices()) {
        return false;
    }

    auto devices = getAllDevices();
    if (mode == SceneMode::Movie) {
        for (auto* device : devices) {
            if (!device) {
                continue;
            }
            if (auto* light = dynamic_cast<Light*>(device)) {
                light->setBrightness(30);
                light->turnOn();
            } else if (auto* tv = dynamic_cast<TV*>(device)) {
                tv->turnOn();
            }
        }
        logger_.log("Scene activated: Movie Mode");
        return true;
    }

    if (mode == SceneMode::Sleep) {
        for (auto* device : devices) {
            if (!device) {
                continue;
            }
            if (auto* light = dynamic_cast<Light*>(device)) {
                light->turnOff();
            } else if (auto* lock = dynamic_cast<DoorLock*>(device)) {
                lock->lock();
            }
        }
        logger_.log("Scene activated: Sleep Mode");
        return true;
    }

    return false;
}

bool SmartHome::addSensor(const std::shared_ptr<Sensor>& sensor, const User& user) {
    if (!user.canManageSensors()) {
        return false;
    }
    if (sensor) {
        sensors_[sensor->getId()] = sensor;
        return true;
    }
    return false;
}

bool SmartHome::addAutomationRule(const AutomationRule& rule, const User& user) {
    if (!user.canManageAutomation()) {
        return false;
    }
    rules_.push_back(rule);
    return true;
}

std::shared_ptr<User> SmartHome::getUser(const std::string& username) const {
    for (const auto& user : users_) {
        if (user && user->getUsername() == username) {
            return user;
        }
    }
    return nullptr;
}

std::shared_ptr<Sensor> SmartHome::getSensor(int id) const {
    auto it = sensors_.find(id);
    if (it != sensors_.end()) {
        return it->second;
    }
    return nullptr;
}

void SmartHome::runAutomation() {
    auto devices = getAllDevices();
    for (const auto& rule : rules_) {
        for (const auto& sensorPair : sensors_) {
            const auto& sensor = sensorPair.second;
            for (const auto& device : devices) {
                if (sensor && device) {
                    if (rule.evaluate(*sensor, *device)) {
                        logger_.log("Rule applied: " + rule.getName());
                    }
                }
            }
        }
    }
}

int SmartHome::getTotalEnergyUsageWatts() const {
    return energyManager_.calculateTotalWatts(getAllDevices());
}

Logger& SmartHome::getLogger() {
    return logger_;
}

std::vector<Device*> SmartHome::getAllDevices() const {
    std::vector<Device*> devices;
    for (const auto& room : rooms_) {
        const auto& roomDevices = room.getDevices();
        devices.insert(devices.end(), roomDevices.begin(), roomDevices.end());
    }
    return devices;
}
