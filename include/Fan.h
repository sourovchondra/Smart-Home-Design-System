#ifndef SMART_HOME_FAN_H
#define SMART_HOME_FAN_H

#include "Device.h"

class Fan : public Device {
public:
    Fan(int id, const std::string& name, const std::string& roomName, int speed);

    void turnOn() override;
    void turnOff() override;
    std::string showStatus() const override;
    std::string getType() const override;
    int getPowerUsageWatts() const override;

    int getSpeed() const;
    void setSpeed(int speed);

private:
    int speed_;
};

#endif
