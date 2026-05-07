#ifndef SMARTHOUSE_H
#define SMARTHOUSE_H

#include "SmartDevice.h"
#include "EnergyStrategy.h" 
#include <functional>
#include <string>

class SmartHouse {
public:
    SmartHouse();
    ~SmartHouse();
    
    SmartHouse(const SmartHouse& other);
    SmartHouse& operator=(const SmartHouse& other);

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
private:
/* 
 * The following Iterator implementation
 * was created with the assistance of Gemini AI
 */
    class Iterator {
    public:
        // tags for std::iterator_traits
        using iterator_category = std::random_access_iterator_tag;
        using value_type        = SmartDevice*;
        using difference_type   = std::ptrdiff_t;
        using pointer           = SmartDevice**;
        using reference         = SmartDevice*&;

        Iterator(SmartDevice** ptr) : m_ptr(ptr) {}

        SmartDevice*& operator*() const { return *m_ptr; }
        Iterator& operator++() { m_ptr++; return *this; }
        Iterator& operator--() { m_ptr--; return *this; }
        bool operator!=(const Iterator& other) const { return m_ptr != other.m_ptr; }
        bool operator==(const Iterator& other) const { return m_ptr == other.m_ptr; }

        // how many steps between two iterators
        difference_type operator-(const Iterator& other) const { return m_ptr - other.m_ptr; }
        
        // move iterator by n steps
        Iterator operator+(difference_type n) const { return Iterator(m_ptr + n); }
        Iterator operator-(difference_type n) const { return Iterator(m_ptr - n); }
        
        // comparison operators
        bool operator<(const Iterator& other) const { return m_ptr < other.m_ptr; }
        bool operator>(const Iterator& other) const { return m_ptr > other.m_ptr; }
        bool operator<=(const Iterator& other) const { return m_ptr <= other.m_ptr; }
        bool operator>=(const Iterator& other) const { return m_ptr >= other.m_ptr; }

        Iterator& operator+=(difference_type n) { m_ptr += n; return *this; }
        Iterator& operator-=(difference_type n) { m_ptr -= n; return *this; }
        SmartDevice*& operator[](difference_type n) const { return m_ptr[n]; }
    private:
        SmartDevice** m_ptr; // pointer to pointer for iteration
    };
public:
    Iterator begin();
    Iterator end();

private:
    struct Impl;   
    Impl* pImpl;   
};

#endif