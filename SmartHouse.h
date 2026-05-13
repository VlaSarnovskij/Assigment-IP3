#ifndef SMARTHOUSE_H
#define SMARTHOUSE_H

#include "SmartDevice.h"
#include "EnergyStrategy.h" 
#include <functional>
#include <string>

class SmartHouse {
private:
    struct Impl;   
    Impl* pImpl;

public:
    SmartHouse();
    
    SmartHouse(const SmartHouse& other);
    SmartHouse& operator=(const SmartHouse& other);

    ~SmartHouse();

    // CRUD
    void addDevice(SmartDevice* device); // Create
    SmartDevice* getDevice(const std::string& name) const; // Read
    void updateDevice(const std::string& name, SmartDevice* newDevice); // Update
    void removeDevice(const std::string& name); // Delete

    void listDevices() const;

    // Pattern Strategy
    void setStrategy(EnergyStrategy* strategy);
    double calculateEnergyUsage(); // will use set strategy

    // Callback
    void performForFiltered(std::function<bool(SmartDevice*)> filter);
/* 
 * The following Iterator implementation
 * was created with the assistance of Gemini AI
 */
    using Iterator = SmartDevice**;
    Iterator begin();
    Iterator end();
};

#endif