#include "SmartDevice.h"
#include "SmartHouse.h"
#include "EnergyStrategy.h"
#include <iostream>
#include <algorithm>

int main() {
    
    SmartHouse myHome;
    myHome.addDevice(new Light());
    myHome.addDevice(new Thermoregulator());

    // polymorphism
    std::cout << "--------polymorphism--------" << std::endl;
    myHome.getDevice("Light")->executeAction();
    try {
        myHome.getDevice("Thermoregulator")->executeAction(); // will throw exception
    } catch (const std::exception& e) {
        std::cout << "Exception caught: " << e.what() << std::endl;
    }
    
    // dynamic_cast 
    std::cout << std::endl;
    std::cout << "----------dynamic_cast-------" << std::endl;
    SmartDevice* device = myHome.getDevice("Thermoregulator");
    std::cout << "Power consumption before setting temperature: " << device->getPowerConsumption() << " W" << std::endl;
    if (Thermoregulator* thermo = dynamic_cast<Thermoregulator*>(device)) {
        thermo->setTemperature(22.5); 
        
        std::cout << "Power consumption after setting temperature: " << device->getPowerConsumption() << " W" << std::endl;
    }

    // strategy
    std::cout << std::endl;
    std::cout << "----------strategy-------" << std::endl;

    CurrentPowerStrategy currentOp;
    DailyForecastStrategy forecastOp;

    myHome.setStrategy(&currentOp); 
    std::cout << "Current load: " << myHome.calculateEnergyUsage() << " W" << std::endl;

    myHome.setStrategy(&forecastOp); 
    std::cout << "Daily forecast: " << myHome.calculateEnergyUsage() << " kWh" << std::endl;
    
    
    std::cout << std::endl;
    std::cout << "----------iterator----------" << std::endl;
    
    myHome.addDevice(new Light());
    myHome.addDevice(new Thermoregulator());
    // now it will be [Light, Thermoregulator, Light, Thermoregulator]
    std::cout << ".......before........" << std::endl;
    myHome.listDevices();
    // iterator
    std::sort(myHome.begin(), myHome.end(), [](SmartDevice* a, SmartDevice* b) { // lambda for sorting by name
        return a->getName() < b->getName();
    });

    // have to be [Light, Light, Thermoregulator, Thermoregulator]
    std::cout << ".......after........" << std::endl;
    myHome.listDevices();

    // callback
    std::cout << std::endl;
    std::cout << "----------callback-------------" << std::endl; 

    std::cout << "Turning on devices (< 100W):" << std::endl;

    myHome.performForFiltered([](SmartDevice* dev) {
        return dev->getPowerConsumption() < 100.0; 
    });
    
    
    std::cout << "Turning on devices (name contains 'Light'):" << std::endl;
    myHome.performForFiltered([](SmartDevice* dev) {
        return dev->getName() == "Light";
    });/* Yes, I realise that perhaps the second example should have been based on the Thermoregulator class, 
    but its 'executeAction()' method hasn't been implemented, so I don't want to use it in the example.
    Pls forgive me :^( */

    // deep copy
    std::cout << std::endl;
    std::cout << "--------deep copy----------" << std::endl;
    
    SmartHouse copyHome = myHome; // copy constructor
    myHome.removeDevice("Light"); // remove one light from original
    std::cout << ".......myHome........" << std::endl;
    myHome.listDevices(); // should show 1 light and 2 thermoregulators
    std::cout << ".........copyHome.........." << std::endl;
    copyHome.listDevices();

    return 0;
}