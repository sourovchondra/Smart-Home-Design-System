#include "AutomationRule.h"

AutomationRule::AutomationRule(int id,
                               const std::string& name,
                                                             ConditionType condition,
                               int sensorId,
                               ComparisonOp op,
                               double threshold,
                               int targetDeviceId,
                               bool turnOn)
    : id_(id),
      name_(name),
            condition_(condition),
      sensorId_(sensorId),
      op_(op),
      threshold_(threshold),
      targetDeviceId_(targetDeviceId),
      turnOn_(turnOn) {}

int AutomationRule::getId() const {
    return id_;
}

std::string AutomationRule::getName() const {
    return name_;
}

bool AutomationRule::evaluate(const Sensor& sensor, Device& device) const {
    if (sensor.getId() != sensorId_) {
        return false;
    }
    if (!isConditionMatch(sensor)) {
        return false;
    }
    if (device.getId() != targetDeviceId_) {
        return false;
    }

    if (compare(sensor.readValue())) {
        if (turnOn_) {
            device.turnOn();
        } else {
            device.turnOff();
        }
        return true;
    }

    return false;
}

bool AutomationRule::isConditionMatch(const Sensor& sensor) const {
    if (condition_ == ConditionType::Temperature) {
        return sensor.getType() == "Temperature";
    }
    if (condition_ == ConditionType::Motion) {
        return sensor.getType() == "Motion";
    }
    return false;
}

bool AutomationRule::compare(double value) const {
    switch (op_) {
        case ComparisonOp::GreaterThan:
            return value > threshold_;
        case ComparisonOp::LessThan:
            return value < threshold_;
        case ComparisonOp::EqualTo:
            return value == threshold_;
        default:
            return false;
    }
}
