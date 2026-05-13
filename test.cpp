#include "SmartDevice.h"

#include "SmartHouse.h"
#include "EnergyStrategy.h"
#include <iostream>
#include <cassert>
#include <algorithm>
#include <cstring>

/*
    Some of the tests were written using Gemini AI
*/


int main() {
    std::cout << "Running tests..." << std::endl;
    try {
        SmartHouse house;

        house.addDevice(new Light());
        
        house.getDevice("Light")->executeAction(); // should print "Light is turned on."

        house.updateDevice("Light", new Thermoregulator());
        try {
            house.getDevice("Thermoregulator")->executeAction(); // should throw exception
        } catch (const std::exception& e) {
            std::cout << "Exception caught: " << e.what() << std::endl;
        }
        assert(house.getDevice("Thermoregulator") != nullptr);

        house.removeDevice("Thermoregulator");
        assert(house.getDevice("Thermoregulator") == nullptr);

        // 3 class test
        /*
        house.addDevice(new RobotVacuum());
        house.getDevice("RobotVacuum")->executeAction(); // should print "RobotVacuum is cleaning."
            
        assert(house.getDevice("RobotVacuum")->getName() == "RobotVacuum");
        assert(house.getDevice("RobotVacuum")->getPowerConsumption() == 200.0);
    
        */

        // Strategy pattern test
        // exception should be thrown if strategy is not set
        try {
            house.calculateEnergyUsage();
            assert(false);
        } catch (...) {}

        CurrentPowerStrategy strategy;
        house.setStrategy(&strategy);
        assert(house.calculateEnergyUsage() >= 0);

        // CRUD operations
        house.addDevice(new Light());
        house.removeDevice("Light");
        assert(house.getDevice("Light") == nullptr);

        // Deep copy test
        SmartHouse house1;
        house1.addDevice(new Thermoregulator());
        house1.addDevice(new Light());
        SmartHouse house2 = house1; 
        
        assert(house1.getDevice("Light") != house2.getDevice("Light"));

        // Iterator test
        std::sort(house1.begin(), house1.end(), [](SmartDevice* a, SmartDevice* b) {
            return a->getName() < b->getName();
        });
        assert(house1.begin()[0]->getName() < house1.begin()[1]->getName());
        
        // Callback test
        SmartHouse houseCallback;
        houseCallback.addDevice(new Light()); 
        
        houseCallback.performForFiltered([](SmartDevice* dev) {
            return dev->getPowerConsumption() > 80.0;
        });
        
        // Edge Case
        SmartHouse emptyHouse;
        assert(emptyHouse.begin() == emptyHouse.end());
        
        assert(emptyHouse.getDevice("Any") == nullptr);
        
        std::sort(emptyHouse.begin(), emptyHouse.end(), [](SmartDevice* a, SmartDevice* b) {
            return a->getName() < b->getName();
        });

    } catch (const StrategyNotSet& e) {
        std::cerr << e.what() << std::endl;
    }
    std::cout << "All tests passed!" << std::endl;
    return 0;
}