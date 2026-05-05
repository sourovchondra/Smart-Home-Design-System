#ifndef SMART_HOME_SMART_HOME_H
#define SMART_HOME_SMART_HOME_H

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "AutomationRule.h"
#include "EnergyManager.h"
#include "Logger.h"
#include "Room.h"
#include "Sensor.h"
#include "User.h"

enum class SceneMode {
    Movie,
    Sleep
};

class SmartHome {
public:
    SmartHome();

    bool addRoom(Room room, const User& user);
    void addUser(const std::shared_ptr<User>& user);
    void displayRooms() const;
    Room* findRoom(const std::string& name);
    bool controlDevice(const std::string& roomName, int deviceId, bool turnOn, const User& user);
    bool activateScene(SceneMode mode, const User& user);
    bool addSensor(const std::shared_ptr<Sensor>& sensor, const User& user);
    bool addAutomationRule(const AutomationRule& rule, const User& user);

    std::shared_ptr<User> getUser(const std::string& username) const;
    std::shared_ptr<Sensor> getSensor(int id) const;

    void runAutomation();
    int getTotalEnergyUsageWatts() const;

    Logger& getLogger();

private:
    std::vector<Room> rooms_;
    std::vector<std::shared_ptr<User>> users_;
    std::map<int, std::shared_ptr<Sensor>> sensors_;
    std::vector<AutomationRule> rules_;

    EnergyManager energyManager_;
    Logger logger_;

    std::vector<Device*> getAllDevices() const;
};

#endif
