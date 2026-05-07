#include "SmartDevice.h"
#include <iostream>

// Light realization

Light::Light() = default;

Light::~Light() = default;

// Prototype
SmartDevice* Light::clone() const {
    return new Light(*this); 
}

void Light::executeAction() {
    std::cout << "Light is turned on." << std::endl;
}

std::string Light::getName() const {
    return "Light";
}

double Light::getPowerConsumption() const {
    return 60.0;
}