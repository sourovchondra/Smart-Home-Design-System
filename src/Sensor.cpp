#include "Sensor.h"

#include <random>

Sensor::Sensor(int id, const std::string& type) : id_(id), type_(type) {}

Sensor::~Sensor() = default;

int Sensor::getId() const {
    return id_;
}

std::string Sensor::getType() const {
    return type_;
}

TemperatureSensor::TemperatureSensor(int id, double temperatureC)
    : Sensor(id, "Temperature"), temperatureC_(temperatureC) {}

double TemperatureSensor::readValue() const {
    static thread_local std::mt19937 rng(std::random_device{}());
    std::normal_distribution<double> drift(temperatureC_, 0.6);
    return drift(rng);
}

void TemperatureSensor::setTemperatureC(double temperatureC) {
    temperatureC_ = temperatureC;
}

MotionSensor::MotionSensor(int id, double motionProbability)
    : Sensor(id, "Motion"), motionProbability_(motionProbability) {}

double MotionSensor::readValue() const {
    static thread_local std::mt19937 rng(std::random_device{}());
    std::bernoulli_distribution motion(motionProbability_);
    return motion(rng) ? 1.0 : 0.0;
}

void MotionSensor::setMotionProbability(double motionProbability) {
    motionProbability_ = motionProbability;
}
