#ifndef SMART_HOME_DEVICE_FACTORY_H
#define SMART_HOME_DEVICE_FACTORY_H

#include <string>

#include "Device.h"

class DeviceFactory {
public:
    Device* createDevice(const std::string& type) const;
    Device* createDevice(const std::string& type,
                         int id,
                         const std::string& name,
                         const std::string& roomName) const;
};

#endif
