#ifndef ENERGY_STRATEGY_H
#define ENERGY_STRATEGY_H

#include <vector>
#include <stdexcept>
#include "SmartDevice.h"

class StrategyNotSet : public std::runtime_error {
public:
    StrategyNotSet() : std::runtime_error("Error: Energy calculation strategy is not set!") {}
};

// Interface
class EnergyStrategy {
public:
    virtual ~EnergyStrategy() = default;
    virtual double calculate(const std::vector<SmartDevice*>& devices) = 0;
};

// Strategy 1
class CurrentPowerStrategy : public EnergyStrategy {
public:
    double calculate(const std::vector<SmartDevice*>& devices) override;
};

// Strategy 2
class DailyForecastStrategy : public EnergyStrategy {
public:
    double calculate(const std::vector<SmartDevice*>& devices) override;
};

#endif