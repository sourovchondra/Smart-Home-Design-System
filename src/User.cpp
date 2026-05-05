#include "User.h"

User::User(const std::string& username) : username_(username), role_("guest") {}

User::~User() = default;

std::string User::getUsername() const {
    return username_;
}

std::string User::getRole() const {
    return role_;
}

bool User::canControlDevices() const {
    return false;
}

bool User::canManageRooms() const {
    return false;
}

bool User::canManageAutomation() const {
    return false;
}

bool User::canManageSensors() const {
    return false;
}

AdminUser::AdminUser(const std::string& username) : User(username) {}

std::string AdminUser::getRole() const {
    return "admin";
}

bool AdminUser::canControlDevices() const {
    return true;
}

bool AdminUser::canManageRooms() const {
    return true;
}

bool AdminUser::canManageAutomation() const {
    return true;
}

bool AdminUser::canManageSensors() const {
    return true;
}
