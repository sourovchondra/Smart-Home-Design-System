#ifndef SMART_HOME_DOOR_LOCK_H
#define SMART_HOME_DOOR_LOCK_H

#include "Device.h"

class DoorLock : public Device {
public:
    DoorLock(int id, const std::string& name, const std::string& roomName);

    void turnOn() override;
    void turnOff() override;
    std::string showStatus() const override;
    std::string getType() const override;
    int getPowerUsageWatts() const override;

    bool isLocked() const;
    void lock();
    void unlock();

private:
    bool locked_;
};

#endif
