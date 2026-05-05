#include "SmartHomeController.h"

SmartHomeController::SmartHomeController() = default;

SmartHomeController& SmartHomeController::getInstance() {
    static SmartHomeController instance;
    return instance;
}

SmartHome& SmartHomeController::getSystem() {
    return system_;
}

void SmartHomeController::runAutomation() {
    system_.runAutomation();
}

void SmartHomeController::displayRooms() const {
    system_.displayRooms();
}
