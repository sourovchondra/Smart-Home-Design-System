#ifndef SMART_HOME_TV_H
#define SMART_HOME_TV_H

#include "Device.h"

class TV : public Device {
public:
    TV(int id, const std::string& name, const std::string& roomName, int channel);

    void turnOn() override;
    void turnOff() override;
    std::string showStatus() const override;
    std::string getType() const override;
    int getPowerUsageWatts() const override;

    int getChannel() const;
    void setChannel(int channel);

private:
    int channel_;
};

#endif
