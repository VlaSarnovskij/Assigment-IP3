#include "SmartHouse.h"
#include <vector>
#include <algorithm>

struct SmartHouse::Impl {
    std::vector<SmartDevice*> devices;
    EnergyStrategy* currentStrategy = nullptr;
};

SmartHouse::SmartHouse() : pImpl(new Impl()) {}

// Deep copy
SmartHouse::SmartHouse(const SmartHouse& other) : pImpl(new Impl()) {
    for (auto dev : other.pImpl->devices) {
        pImpl->devices.push_back(dev->clone()); // Pattern Prototype
    }
    // copy strategy
    pImpl->currentStrategy = other.pImpl->currentStrategy;
}

SmartHouse::~SmartHouse() {
    for (auto dev : pImpl->devices) { // 'auto' ~ 'SmartDevice*' (but better)
        delete dev;
    }
    delete pImpl;
}

SmartHouse& SmartHouse::operator=(const SmartHouse& other) {
    if (this != &other) {
        // Clean up existing resources
        for (auto dev : pImpl->devices) {
            delete dev;
        }
        pImpl->devices.clear();

        // Copy devices from other
        for (auto dev : other.pImpl->devices) {
            pImpl->devices.push_back(dev->clone());
        }

        // Copy strategy
        pImpl->currentStrategy = other.pImpl->currentStrategy;
    }
    return *this;
}

// CRUD operations
void SmartHouse::addDevice(SmartDevice* device) {
    if (device) {
        pImpl->devices.push_back(device);
    }
}

SmartDevice* SmartHouse::getDevice(const std::string& name) const {
    for (auto dev : pImpl->devices) {
        if (dev->getName() == name) return dev;
    }
    return nullptr;
}

void SmartHouse::updateDevice(const std::string& name, SmartDevice* newDevice) {
    for (auto& dev : pImpl->devices) {
        if (dev->getName() == name) {
            delete dev;      
            dev = newDevice; 
            return;
        }
    }
}

void SmartHouse::removeDevice(const std::string& name) {
    auto& v = pImpl->devices;
    for (auto it = v.begin(); it != v.end(); ++it) {
        if ((*it)->getName() == name) {
            delete *it;      
            v.erase(it);     
            return;
        }
    }
}

void SmartHouse::listDevices() const {
    std::cout << "--- Smart House Devices ---" << std::endl;
    for (auto dev : pImpl->devices) {
        std::cout << "- " << dev->getName() 
                  << " (Consumes: " << dev->getPowerConsumption() << "W)" << std::endl;
    }
}


void SmartHouse::setStrategy(EnergyStrategy* strategy) {
    pImpl->currentStrategy = strategy;
}

double SmartHouse::calculateEnergyUsage() {
    if (!pImpl->currentStrategy) {
        throw std::runtime_error("StrategyNotSet");
    }
    return pImpl->currentStrategy->calculate(pImpl->devices);
}

void SmartHouse::performForFiltered(std::function<bool(SmartDevice*)> filter) {
    for (auto dev : pImpl->devices) {
        if (filter(dev)) { 
            dev->executeAction(); 
        }
    }
}

// begin() first element adress
SmartHouse::Iterator SmartHouse::begin() {
    if (pImpl->devices.empty()) {
        return Iterator(nullptr);
    }
    return Iterator(&pImpl->devices[0]);
}

// end() last element adress + 1 (nullptr)
SmartHouse::Iterator SmartHouse::end() {
    if (pImpl->devices.empty()) {
        return Iterator(nullptr);
    }
    return Iterator(&pImpl->devices[0] + pImpl->devices.size());
}
