/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ @ desktop-linux]
** File description:
** BatteryModule
*/

#include "modules/BatteryModule.hpp"
#include <iostream>
#include "displays/ncurses/LineGraph.hpp"
#include <fstream>

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/ps/IOPowerSources.h>
#include <IOKit/ps/IOPSKeys.h>
#endif

Krell::BatteryModule::BatteryModule() : AModule("Battery")
{
    auto graph = std::make_shared<LineGraph>("Battery level");
    _graphics.push_back(graph);
    #ifdef __linux__
    const std::vector<std::string> possiblePaths = {
        "/sys/class/power_supply/BAT0/",
        "/sys/class/power_supply/BAT1/",
        "/sys/class/power_supply/battery/"
    };
    for (const auto& path : possiblePaths) {
        std::ifstream test(path + "status");
        if (test.good()) {
            _basepath = path;
            break;
        }
    }
    if (_basepath.empty()) {
        _hadbattery = false;
        return;
    }
    #elif defined(__APPLE__)
    CFTypeRef powerInfo = IOPSCopyPowerSourcesInfo();
    CFArrayRef powerSourcesList = IOPSCopyPowerSourcesList(powerInfo);
    _hadbattery = powerSourcesList && CFArrayGetCount(powerSourcesList) > 0;

    if (powerInfo) CFRelease(powerInfo);
    if (powerSourcesList) CFRelease(powerSourcesList);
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
    _batterylvlHistory.push_back(_capacity);
    if (_batterylvlHistory.size() > 32) {
        _batterylvlHistory.erase(_batterylvlHistory.begin());
    }
    if (!_graphics.empty()) {
        _graphics[0]->setTitle("Battery level: " + 
            std::to_string(static_cast<int>(_capacity)) + "%");
        _graphics[0]->updateData(_batterylvlHistory);
    }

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
    if (_capacity == 0) {
        int charge_full = readIntFromFile("charge_full");
        int charge_now = readIntFromFile("charge_now");
        if (charge_full > 0) {
            _capacity = (charge_now * 100) / charge_full;
        }
    }
    #elif defined(__APPLE__)
    CFTypeRef powerInfo = IOPSCopyPowerSourcesInfo();
    CFArrayRef powerSourcesList = IOPSCopyPowerSourcesList(powerInfo);

    if (!powerSourcesList || CFArrayGetCount(powerSourcesList) == 0) {
        if (powerInfo) CFRelease(powerInfo);
        if (powerSourcesList) CFRelease(powerSourcesList);
        return (0);
    }
    CFDictionaryRef powerSource = IOPSGetPowerSourceDescription(powerInfo, CFArrayGetValueAtIndex(powerSourcesList, 0));
    if (powerSource) {
        CFNumberRef capacityRef = (CFNumberRef)CFDictionaryGetValue(powerSource, CFSTR(kIOPSCurrentCapacityKey));
        if (capacityRef) {
            CFNumberGetValue(capacityRef, kCFNumberIntType, &_capacity);
        }
    }
    if (powerInfo)
        CFRelease(powerInfo);
    if (powerSourcesList)
        CFRelease(powerSourcesList);
    #endif
    return (_capacity);
}

std::string Krell::BatteryModule::getStatus()
{
    #ifdef __linux__
    _status = readStringFromFile("status");
    #elif defined(__APPLE__)
       CFTypeRef powerInfo = IOPSCopyPowerSourcesInfo();
    CFArrayRef powerSourcesList = IOPSCopyPowerSourcesList(powerInfo);

    if (!powerSourcesList || CFArrayGetCount(powerSourcesList) == 0) {
        if (powerInfo) CFRelease(powerInfo);
        if (powerSourcesList) CFRelease(powerSourcesList);
        return (0);
    }
    CFDictionaryRef powerSource = IOPSGetPowerSourceDescription(powerInfo, CFArrayGetValueAtIndex(powerSourcesList, 0));
    if (powerSource) {
        CFStringRef powerState = (CFStringRef)CFDictionaryGetValue(powerSource, CFSTR(kIOPSPowerSourceStateKey));
        if (powerState) {
            if (CFEqual(powerState, CFSTR(kIOPSACPowerValue))) {
                _status = "Charging";
            } else if (CFEqual(powerState, CFSTR(kIOPSBatteryPowerValue))) {
                _status = "Discharging";
            }
        }
    }
    if (powerInfo)
        CFRelease(powerInfo);
    if (powerSourcesList)
        CFRelease(powerSourcesList);
    #endif
    return (_status);
}

double  Krell::BatteryModule::getCurrent()
{
    #ifdef __linux__
    int current = readIntFromFile("current_now");
    if (current == 0) {
        current = readIntFromFile("power_now");
    }
    _current = current / 1000000.0;
    #endif
    return (_current);
}

double  Krell::BatteryModule::getVoltage()
{
    #ifdef __linux__
    int voltage = readIntFromFile("voltage_now");
    if (voltage == 0) {
        voltage = readIntFromFile("voltage");
    }
    _voltage = voltage / 1000000.0;
    #endif
    return (_voltage);
}
