#ifndef SMART_HOME_CONTROLLER_H
#define SMART_HOME_CONTROLLER_H

#include "SmartHome.h"

class SmartHomeController {
public:
    static SmartHomeController& getInstance();

    SmartHomeController(const SmartHomeController& other) = delete;
    SmartHomeController& operator=(const SmartHomeController& other) = delete;

    SmartHome& getSystem();
    void runAutomation();
    void displayRooms() const;

private:
    SmartHomeController();

    SmartHome system_;
};

#endif
