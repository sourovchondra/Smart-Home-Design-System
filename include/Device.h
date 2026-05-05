#ifndef SMART_HOME_DEVICE_H
#define SMART_HOME_DEVICE_H

#include <string>

class Device {
public:
    Device(int id, const std::string& name, const std::string& roomName);
    virtual ~Device();

    int getId() const;
    std::string getName() const;
    std::string getRoomName() const;
    bool isOn() const;
    void setStatus(bool on);

    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual std::string showStatus() const = 0;

    virtual std::string getType() const = 0;
    virtual int getPowerUsageWatts() const = 0;

protected:
    void setPowerState(bool on);

private:
    int id_;
    std::string name_;
    std::string roomName_;
    bool powerOn_;
};

#endif
