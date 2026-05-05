#ifndef SMART_HOME_LIGHT_H
#define SMART_HOME_LIGHT_H

#include "Device.h"

class Light : public Device {
public:
    Light(int id, const std::string& name, const std::string& roomName, int brightness);

    void turnOn() override;
    void turnOff() override;
    std::string showStatus() const override;
    std::string getType() const override;
    int getPowerUsageWatts() const override;

    int getBrightness() const;
    void setBrightness(int level);

private:
    int brightness_;
};

#endif
