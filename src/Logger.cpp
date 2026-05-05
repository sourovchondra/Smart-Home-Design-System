#include "Logger.h"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

Logger::Logger(const std::string& filePath) : filePath_(filePath) {}

void Logger::log(const std::string& message) {
    std::string entry = buildTimestamp() + " " + message;
    entries_.push_back(entry);

    std::ofstream out(filePath_, std::ios::app);
    if (out.is_open()) {
        out << entry << "\n";
    }
}

const std::vector<std::string>& Logger::getEntries() const {
    return entries_;
}

std::string Logger::getLogFilePath() const {
    return filePath_;
}

std::string Logger::buildTimestamp() const {
    auto now = std::chrono::system_clock::now();
    std::time_t timeNow = std::chrono::system_clock::to_time_t(now);
    std::tm localTime{};
#if defined(_WIN32)
    localtime_s(&localTime, &timeNow);
#else
    localtime_r(&timeNow, &localTime);
#endif

    std::ostringstream out;
    out << "[" << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "]";
    return out.str();
}
