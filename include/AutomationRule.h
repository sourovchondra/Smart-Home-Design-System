#ifndef SMART_HOME_AUTOMATION_RULE_H
#define SMART_HOME_AUTOMATION_RULE_H

#include <memory>
#include <string>

#include "Device.h"
#include "Sensor.h"

enum class ComparisonOp {
    GreaterThan,
    LessThan,
    EqualTo
};

enum class ConditionType {
    Temperature,
    Motion
};

class AutomationRule {
public:
    AutomationRule(int id,
                   const std::string& name,
                   ConditionType condition,
                   int sensorId,
                   ComparisonOp op,
                   double threshold,
                   int targetDeviceId,
                   bool turnOn);

    int getId() const;
    std::string getName() const;

    bool evaluate(const Sensor& sensor, Device& device) const;

private:
    bool compare(double value) const;
    bool isConditionMatch(const Sensor& sensor) const;

    int id_;
    std::string name_;
    ConditionType condition_;
    int sensorId_;
    ComparisonOp op_;
    double threshold_;
    int targetDeviceId_;
    bool turnOn_;
};

#endif
