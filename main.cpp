#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include "AC.h"
#include "AutomationRule.h"
#include "Camera.h"
#include "DeviceFactory.h"
#include "DoorLock.h"
#include "Fan.h"
#include "Light.h"
#include "Sensor.h"
#include "SmartHomeController.h"
#include "TV.h"
/*g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o smart_home
./smart_home*/
namespace {

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Try again.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

std::string readNonEmptyLine(const std::string& prompt) {
    std::string value = readLine(prompt);
    if (value.empty()) {
        throw std::invalid_argument("Input cannot be empty.");
    }
    return value;
}

void showMainMenu() {
    std::cout << "\n=== Smart Home CLI ===\n";
    std::cout << "1. Manage rooms\n";
    std::cout << "2. Add/remove devices\n";
    std::cout << "3. Control devices\n";
    std::cout << "4. Run automation\n";
    std::cout << "5. Activate scenes\n";
    std::cout << "0. Exit\n";
}

void showRoomMenu() {
    std::cout << "\n--- Manage Rooms ---\n";
    std::cout << "1. List rooms\n";
    std::cout << "2. Add room\n";
    std::cout << "0. Back\n";
}

void showDeviceMenu() {
    std::cout << "\n--- Devices ---\n";
    std::cout << "1. Add device\n";
    std::cout << "2. Remove device\n";
    std::cout << "0. Back\n";
}

void showSceneMenu() {
    std::cout << "\n--- Scenes ---\n";
    std::cout << "1. Movie Mode\n";
    std::cout << "2. Sleep Mode\n";
    std::cout << "0. Back\n";
}

std::string readDeviceType() {
    std::cout << "\nDevice Types: Light, Fan, AC, TV, DoorLock, Camera\n";
    return readNonEmptyLine("Type: ");
}

void configureDevice(Device* device, const std::string& type) {
    if (!device) {
        return;
    }

    // Runtime polymorphism: downcast from base pointer to concrete type.
    if (type == "Light") {
        auto* light = dynamic_cast<Light*>(device);
        if (light) {
            int brightness = readInt("Brightness (0-100): ");
            light->setBrightness(brightness);
        }
    } else if (type == "Fan") {
        auto* fan = dynamic_cast<Fan*>(device);
        if (fan) {
            int speed = readInt("Speed (1-5): ");
            fan->setSpeed(speed);
        }
    } else if (type == "AC") {
        auto* ac = dynamic_cast<AC*>(device);
        if (ac) {
            int temp = readInt("Target temperature (C): ");
            ac->setTargetTempC(temp);
        }
    } else if (type == "TV") {
        auto* tv = dynamic_cast<TV*>(device);
        if (tv) {
            int channel = readInt("Channel: ");
            tv->setChannel(channel);
        }
    } else if (type == "DoorLock") {
        auto* lock = dynamic_cast<DoorLock*>(device);
        if (lock) {
            int locked = readInt("Locked? (1=yes, 0=no): ");
            if (locked == 1) {
                lock->lock();
            } else {
                lock->unlock();
            }
        }
    } else if (type == "Camera") {
        auto* camera = dynamic_cast<Camera*>(device);
        if (camera) {
            int recording = readInt("Recording? (1=yes, 0=no): ");
            camera->setRecording(recording == 1);
        }
    }
}

void seedSampleData(SmartHome& home, const User& admin) {
    Room livingRoom("Living Room");
    livingRoom.addDevice(new Light(1, "Main Light", "Living Room", 70));
    livingRoom.addDevice(new Fan(2, "Ceiling Fan", "Living Room", 3));
    livingRoom.addDevice(new TV(3, "Smart TV", "Living Room", 12));

    Room bedroom("Bedroom");
    bedroom.addDevice(new AC(4, "AC", "Bedroom", 23));
    bedroom.addDevice(new DoorLock(5, "Bedroom Door", "Bedroom"));
    bedroom.addDevice(new Camera(6, "Bed Cam", "Bedroom", false));

    home.addRoom(std::move(livingRoom), admin);
    home.addRoom(std::move(bedroom), admin);

    auto tempSensor = std::make_shared<TemperatureSensor>(100, 31.0);
    auto motionSensor = std::make_shared<MotionSensor>(200, 1.0);
    home.addSensor(tempSensor, admin);
    home.addSensor(motionSensor, admin);

    AutomationRule coolRoomRule(1,
                                "Cool Room",
                                ConditionType::Temperature,
                                100,
                                ComparisonOp::GreaterThan,
                                30.0,
                                4,
                                true);
    AutomationRule motionLightRule(2,
                                   "Motion Lights",
                                   ConditionType::Motion,
                                   200,
                                   ComparisonOp::GreaterThan,
                                   0.5,
                                   1,
                                   true);
    home.addAutomationRule(coolRoomRule, admin);
    home.addAutomationRule(motionLightRule, admin);
}

void runDemo(SmartHome& home, const User& admin) {
    std::cout << "\n--- Demo: Device Control ---\n";
    home.controlDevice("Living Room", 3, true, admin);
    home.controlDevice("Bedroom", 4, true, admin);

    std::cout << "\n--- Demo: Scenes ---\n";
    home.activateScene(SceneMode::Movie, admin);
    home.activateScene(SceneMode::Sleep, admin);

    std::cout << "\n--- Demo: Automation ---\n";
    home.runAutomation();

    std::cout << "\n--- Demo: Current Rooms ---\n";
    home.displayRooms();

    std::cout << "\n--- Demo: Energy Usage ---\n";
    std::cout << "Total usage: " << home.getTotalEnergyUsageWatts() << "W\n";

    std::cout << "\n--- Demo: Logs ---\n";
    for (const auto& entry : home.getLogger().getEntries()) {
        std::cout << entry << "\n";
    }
}

} // namespace

int main() {
    auto& controller = SmartHomeController::getInstance();
    SmartHome& home = controller.getSystem();
    DeviceFactory factory;

    auto admin = std::make_shared<AdminUser>("admin");
    home.addUser(admin);
    const User& currentUser = *admin;

    seedSampleData(home, currentUser);
    runDemo(home, currentUser);

    bool running = true;
    while (running) {
        try {
            showMainMenu();
            int choice = readInt("Select: ");
            switch (choice) {
                case 1: {
                    bool roomMenu = true;
                    while (roomMenu) {
                        showRoomMenu();
                        int roomChoice = readInt("Select: ");
                        if (roomChoice == 1) {
                            home.displayRooms();
                        } else if (roomChoice == 2) {
                            if (!currentUser.canManageRooms()) {
                                throw std::runtime_error("Unauthorized: cannot add rooms.");
                            }
                            std::string name = readNonEmptyLine("Room name: ");
                            Room room(name);
                            if (!home.addRoom(std::move(room), currentUser)) {
                                throw std::runtime_error("Room creation failed.");
                            }
                        } else if (roomChoice == 0) {
                            roomMenu = false;
                        } else {
                            throw std::invalid_argument("Invalid room menu option.");
                        }
                    }
                    break;
                }
                case 2: {
                    bool deviceMenu = true;
                    while (deviceMenu) {
                        showDeviceMenu();
                        int deviceChoice = readInt("Select: ");
                        if (deviceChoice == 1) {
                            std::string roomName = readNonEmptyLine("Room name: ");
                            Room* room = home.findRoom(roomName);
                            if (!room) {
                                throw std::invalid_argument("Room not found.");
                            }

                            std::string type = readDeviceType();
                            int id = readInt("Device ID: ");
                            if (id <= 0) {
                                throw std::invalid_argument("Invalid device ID.");
                            }
                            std::string name = readNonEmptyLine("Device name: ");

                            // Runtime polymorphism: create concrete device via base pointer.
                            Device* device = factory.createDevice(type, id, name, roomName);
                            if (!device) {
                                throw std::invalid_argument("Unknown device type.");
                            }

                            configureDevice(device, type);
                            room->addDevice(device);
                            std::cout << "Device added.\n";
                        } else if (deviceChoice == 2) {
                            std::string roomName = readNonEmptyLine("Room name: ");
                            Room* room = home.findRoom(roomName);
                            if (!room) {
                                throw std::invalid_argument("Room not found.");
                            }
                            int id = readInt("Device ID to remove: ");
                            if (!room->findDeviceById(id)) {
                                throw std::out_of_range("Invalid device ID.");
                            }
                            room->removeDevice(id);
                            std::cout << "Device removed.\n";
                        } else if (deviceChoice == 0) {
                            deviceMenu = false;
                        } else {
                            throw std::invalid_argument("Invalid device menu option.");
                        }
                    }
                    break;
                }
                case 3: {
                    if (!currentUser.canControlDevices()) {
                        throw std::runtime_error("Unauthorized: cannot control devices.");
                    }
                    std::string roomName = readNonEmptyLine("Room name: ");
                    int id = readInt("Device ID: ");
                    int onOff = readInt("1=ON, 0=OFF: ");
                    if (onOff != 0 && onOff != 1) {
                        throw std::invalid_argument("Invalid ON/OFF selection.");
                    }
                    bool ok = home.controlDevice(roomName, id, onOff == 1, currentUser);
                    if (!ok) {
                        throw std::out_of_range("Invalid room or device ID.");
                    }
                    break;
                }
                case 4:
                    controller.runAutomation();
                    std::cout << "Automation run completed.\n";
                    break;
                case 5: {
                    if (!currentUser.canControlDevices()) {
                        throw std::runtime_error("Unauthorized: cannot activate scenes.");
                    }
                    bool sceneMenu = true;
                    while (sceneMenu) {
                        showSceneMenu();
                        int sceneChoice = readInt("Select: ");
                        if (sceneChoice == 1) {
                            if (!home.activateScene(SceneMode::Movie, currentUser)) {
                                throw std::runtime_error("Unable to activate Movie Mode.");
                            }
                        } else if (sceneChoice == 2) {
                            if (!home.activateScene(SceneMode::Sleep, currentUser)) {
                                throw std::runtime_error("Unable to activate Sleep Mode.");
                            }
                        } else if (sceneChoice == 0) {
                            sceneMenu = false;
                        } else {
                            throw std::invalid_argument("Invalid scene menu option.");
                        }
                    }
                    break;
                }
                case 0:
                    running = false;
                    break;
                default:
                    throw std::invalid_argument("Unknown option.");
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << "\n";
        }
    }

    std::cout << "Goodbye.\n";
    return 0;
}
