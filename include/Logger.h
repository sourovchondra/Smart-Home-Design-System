#ifndef SMART_HOME_LOGGER_H
#define SMART_HOME_LOGGER_H

#include <string>
#include <vector>

class Logger {
public:
    explicit Logger(const std::string& filePath = "smart_home.log");

    void log(const std::string& message);
    const std::vector<std::string>& getEntries() const;

    std::string getLogFilePath() const;

private:
    std::string filePath_;
    std::vector<std::string> entries_;

    std::string buildTimestamp() const;
};

#endif
