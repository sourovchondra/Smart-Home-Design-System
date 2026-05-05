#ifndef SMART_HOME_CAMERA_H
#define SMART_HOME_CAMERA_H

#include "Device.h"

class Camera : public Device {
public:
    Camera(int id, const std::string& name, const std::string& roomName, bool recording);

    void turnOn() override;
    void turnOff() override;
    std::string showStatus() const override;
    std::string getType() const override;
    int getPowerUsageWatts() const override;

    bool isRecording() const;
    void setRecording(bool recording);

private:
    bool recording_;
};

#endif
