#ifndef SMART_HOME_ROOM_H
#define SMART_HOME_ROOM_H

#include <string>
#include <vector>

#include "Device.h"

class Room {
public:
    explicit Room(const std::string& name);
    ~Room();

    Room(const Room& other) = delete;
    Room& operator=(const Room& other) = delete;
    Room(Room&& other) = default;
    Room& operator=(Room&& other) = default;

    std::string getName() const;
    void addDevice(Device* device);
    void removeDevice(int id);
    void displayDevices() const;
    const std::vector<Device*>& getDevices() const;

    Device* findDeviceById(int id) const;

private:
    std::string name_;
    std::vector<Device*> devices_;
};

#endif
