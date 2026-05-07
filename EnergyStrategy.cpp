#include "EnergyStrategy.h"

// Sum of current power consumption
double CurrentPowerStrategy::calculate(const std::vector<SmartDevice*>& devices) {
    double total = 0;
    for (auto dev : devices) {
        total += dev->getPowerConsumption();
    }
    return total; // Result in Wh
}

// Consumption for 24 hours
double DailyForecastStrategy::calculate(const std::vector<SmartDevice*>& devices) {
    double totalPerhour = 0;
    for (auto dev : devices) {
        totalPerhour += dev->getPowerConsumption();
    }
    return (totalPerhour * 24) / 1000; // Result in kWh
}