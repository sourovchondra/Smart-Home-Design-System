#ifndef SMART_HOME_AC_H
#define SMART_HOME_AC_H

#include "Device.h"

class AC : public Device {
public:
    AC(int id, const std::string& name, const std::string& roomName, int targetTempC);

    void turnOn() override;
    void turnOff() override;
    std::string showStatus() const override;
    std::string getType() const override;
    int getPowerUsageWatts() const override;

    int getTargetTempC() const;
    void setTargetTempC(int tempC);

private:
    int targetTempC_;
};

#endif
