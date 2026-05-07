#ifndef SMARTDEVICE_H
#define SMARTDEVICE_H

#include <string>
#include <iostream>

class SmartDevice {
public:
    virtual ~SmartDevice() = default; // '= default' ~ '= { }' (but better)
    
    // for deep copying
    virtual SmartDevice* clone() const = 0;
    
    // polymorphic action
    virtual void executeAction() = 0;
    
    virtual std::string getName() const = 0;
    virtual double getPowerConsumption() const = 0;
};

class Light : public SmartDevice {
public:
    Light();
    ~Light() override;

    SmartDevice* clone() const override; 
    void executeAction() override;
    std::string getName() const override;
    double getPowerConsumption() const override;
};

class Thermoregulator : public SmartDevice {
private:
    double requiredTemp;
    double powerConsumption;
public:
    Thermoregulator();
    ~Thermoregulator() override;

    SmartDevice* clone() const override; 
    void executeAction() override;
    std::string getName() const override;
    double getPowerConsumption() const override;

    void setTemperature(double temp);
};

#endif