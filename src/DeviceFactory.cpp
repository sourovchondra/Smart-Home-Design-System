#include "DeviceFactory.h"

#include "AC.h"
#include "Camera.h"
#include "DoorLock.h"
#include "Fan.h"
#include "Light.h"
#include "TV.h"

Device* DeviceFactory::createDevice(const std::string& type) const {
    return createDevice(type, 0, type, "Unassigned");
}

Device* DeviceFactory::createDevice(const std::string& type,
                                    int id,
                                    const std::string& name,
                                    const std::string& roomName) const {
    if (type == "Light") {
        return new Light(id, name, roomName, 50);
    }
    if (type == "Fan") {
        return new Fan(id, name, roomName, 2);
    }
    if (type == "AC") {
        return new AC(id, name, roomName, 24);
    }
    if (type == "TV") {
        return new TV(id, name, roomName, 1);
    }
    if (type == "DoorLock") {
        return new DoorLock(id, name, roomName);
    }
    if (type == "Camera") {
        return new Camera(id, name, roomName, false);
    }

    return nullptr;
}
