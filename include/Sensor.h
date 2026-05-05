#ifndef SMART_HOME_SENSOR_H
#define SMART_HOME_SENSOR_H

#include <string>

class Sensor {
public:
    Sensor(int id, const std::string& type);
    virtual ~Sensor();

    int getId() const;
    std::string getType() const;

    virtual double readValue() const = 0;

private:
    int id_;
    std::string type_;
};

class TemperatureSensor : public Sensor {
public:
    TemperatureSensor(int id, double temperatureC);

    double readValue() const override;
    void setTemperatureC(double temperatureC);

private:
    double temperatureC_;
};

class MotionSensor : public Sensor {
public:
    MotionSensor(int id, double motionProbability);

    double readValue() const override;
    void setMotionProbability(double motionProbability);

private:
    double motionProbability_;
};

#endif
