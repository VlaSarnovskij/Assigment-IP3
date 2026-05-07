#include "SmartDevice.h"
#include <iostream>
#include <stdexcept>

class NotImplementedException : public std::logic_error {
public:
    NotImplementedException() : std::logic_error("Action not implemented for this device!") {}
};

// Thermoregulator realization

Thermoregulator::Thermoregulator() : requiredTemp(20.0), powerConsumption(150.0) {}

Thermoregulator::~Thermoregulator() = default;

SmartDevice* Thermoregulator::clone() const {
    return new Thermoregulator(*this);
}

void Thermoregulator::executeAction() {
    throw NotImplementedException(); 
}

std::string Thermoregulator::getName() const {
    return "Thermoregulator";
}

double Thermoregulator::getPowerConsumption() const {
    return powerConsumption;
}

void Thermoregulator::setTemperature(double temp) {
    if (temp > this->requiredTemp) {
        std::cout << "Increasing temperature to " << temp << " C." << std::endl;
        this->powerConsumption += (temp - this->requiredTemp) * 0.5; 
    } else if (temp < this->requiredTemp) {
        std::cout << "Decreasing temperature to " << temp << " C." << std::endl;
        this->powerConsumption -= (this->requiredTemp - temp) * 0.2;
    }
    this->requiredTemp = temp;
}