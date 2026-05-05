#ifndef SMART_HOME_USER_H
#define SMART_HOME_USER_H

#include <string>

class User {
public:
    explicit User(const std::string& username);
    virtual ~User();

    std::string getUsername() const;
    virtual std::string getRole() const;
    virtual bool canControlDevices() const;
    virtual bool canManageRooms() const;
    virtual bool canManageAutomation() const;
    virtual bool canManageSensors() const;

private:
    std::string username_;
    std::string role_;
};

class AdminUser : public User {
public:
    explicit AdminUser(const std::string& username);

    std::string getRole() const override;
    bool canControlDevices() const override;
    bool canManageRooms() const override;
    bool canManageAutomation() const override;
    bool canManageSensors() const override;
};

#endif
