/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ @ desktop-linux]
** File description:
** BatteryModule
*/

#include "modules/BatteryModule.hpp"
#include <iostream>
#include <fstream>

Krell::BatteryModule::BatteryModule() : AModule("Battery")
{
    #ifdef __linux__
    _basepath = "/sys/class/power_supply/BAT0/";
    std::ifstream battery_check(_basepath + "capacity");
    _hadbattery = battery_check.good();
    #elif defined(__APPLE__)
    _basepath = "";
    _hadbattery = false; // À implémenter avec IOKit
    #elif defined(WIN32)
    _basepath = "";
    _hadbattery = false; // À implémenter avec l'API Windows
    #else
    _basepath = "";
    _hadbattery = false;
    #endif
    _capacity = 0;
    _current = 0.0;
    _voltage = 0.0;
    _status = "Unknown";
    _hadbattery = true;
}

Krell::BatteryModule::~BatteryModule() = default;

void Krell::BatteryModule::update()
{
    if (!_hadbattery)
        return;
    getCapacity();
    getStatus();
    getCurrent();
    getVoltage();
}

std::vector<std::string> Krell::BatteryModule::getRawData() const
{
    std::vector<std::string> data;
    
    if (!_hadbattery) {
        data.push_back("No battery detected on this device !\n");
        return data;
    }
    data.push_back("Capacity: " + std::to_string(_capacity) + "%");
    data.push_back("Status: " + _status);
    data.push_back("Current: " + std::to_string(_current) + "A");
    data.push_back("Voltage: " + std::to_string(_voltage) + "V");
    return data;
}

int Krell::BatteryModule::readIntFromFile(const std::string& filename)
{
    std::ifstream file(_basepath + filename);
    int value;

    if (file >> value) {
        return value;
    }
    return -1;
}

std::string Krell::BatteryModule::readStringFromFile(const std::string& filename)
{
    std::ifstream file(_basepath + filename);
    std::string value;

    if (file >> value) {
        return value;
    }
    return "Unknown";
}

int Krell::BatteryModule::getCapacity()
{
    #ifdef __linux__
    _capacity = readIntFromFile("capacity");
    #elif defined(__APPLE__)
    _capacity = 0;
    #elif defined(WIN32)
    _capacity = 0;
    #else
    _capacity = 0;
    #endif
    return (_capacity);
}

std::string Krell::BatteryModule::getStatus()
{
    #ifdef __linux__
    _status = readStringFromFile("status");
    #elif defined(__APPLE__)
    _status = 0;
    #elif defined(WIN32)
    _status = 0;
    #else
    _status = 0;
    #endif
    return (_status);
}

double  Krell::BatteryModule::getCurrent()
{
    #ifdef __linux__
    _current = readIntFromFile("current_now") / 1000000.0; // En Ampere.
    #elif defined(__APPLE__)
    _current = 0;
    #elif defined(WIN32)
    _current = 0;
    #else
    _current = 0;
    #endif
    return (_current);
}

double  Krell::BatteryModule::getVoltage()
{
    #ifdef __linux__
    _voltage = readIntFromFile("voltage_now") / 1000000.0; // En Volt
     #elif defined(__APPLE__)
    _voltage = 0;
    #elif defined(WIN32)
    _voltage = 0;
    #else
    _voltage = 0;
    #endif
    return (_voltage);
}