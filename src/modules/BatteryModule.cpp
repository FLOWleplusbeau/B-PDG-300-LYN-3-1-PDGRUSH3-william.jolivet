/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ @ desktop-linux]
** File description:
** BatteryModule
*/

#include "../../include/modules/BatteryModule.hpp"
#include "../../include/displays/ncurses/LineGraph.hpp"
#include <fstream>
#include <iostream>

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
            this->_basepath = path;
            break;
        }
    }
    if (this->_basepath.empty()) {
        this->_hadbattery = false;
        return;
    }
    #elif defined(__APPLE__)
    CFTypeRef powerInfo = IOPSCopyPowerSourcesInfo();
    CFArrayRef powerSourcesList = IOPSCopyPowerSourcesList(powerInfo);
    this->_hadbattery = powerSourcesList && CFArrayGetCount(powerSourcesList) > 0;

    if (powerInfo) CFRelease(powerInfo);
    if (powerSourcesList) CFRelease(powerSourcesList);
    #endif
    this->_capacity = 0;
    this->_current = 0.0;
    this->_voltage = 0.0;
    this->_status = "Unknown";
    this->_hadbattery = true;
}

Krell::BatteryModule::~BatteryModule() = default;

void Krell::BatteryModule::update()
{
    if (!this->_hadbattery)
        return;
    getCapacity();
    getStatus();
    getCurrent();
    getVoltage();
    this->_batterylvlHistory.push_back(this->_capacity);
    if (this->_batterylvlHistory.size() > 32) {
        this->_batterylvlHistory.erase(this->_batterylvlHistory.begin());
    }
    if (!this->_graphics.empty()) {
        this->_graphics[0]->setTitle("Battery level: " +
            std::to_string(static_cast<int>(this->_capacity)) + "%");
        this->_graphics[0]->updateData(this->_batterylvlHistory);
    }

}

std::vector<std::string> Krell::BatteryModule::getRawData() const
{
    std::vector<std::string> data;

    if (!this->_hadbattery) {
        data.push_back("No battery detected on this device !\n");
        return data;
    }
    data.push_back("Capacity: " + std::to_string(this->_capacity) + "%");
    data.push_back("Status: " + this->_status);
    data.push_back("Current: " + std::to_string(this->_current) + "A");
    data.push_back("Voltage: " + std::to_string(this->_voltage) + "V");
    return data;
}

int Krell::BatteryModule::readIntFromFile(const std::string& filename)
{
    std::ifstream file(this->_basepath + filename);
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
    this->_capacity = readIntFromFile("capacity");
    if (this->_capacity == 0) {
        int charge_full = readIntFromFile("charge_full");
        int charge_now = readIntFromFile("charge_now");
        if (charge_full > 0) {
            this->_capacity = (charge_now * 100) / charge_full;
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
    return (this->_capacity);
}

std::string Krell::BatteryModule::getStatus()
{
    #ifdef __linux__
    this->_status = readStringFromFile("status");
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
                this->_status = "Charging";
            } else if (CFEqual(powerState, CFSTR(kIOPSBatteryPowerValue))) {
                this->_status = "Discharging";
            }
        }
    }
    if (powerInfo)
        CFRelease(powerInfo);
    if (powerSourcesList)
        CFRelease(powerSourcesList);
    #endif
    return (this->_status);
}

double  Krell::BatteryModule::getCurrent()
{
    #ifdef __linux__
    int current = readIntFromFile("current_now");
    if (current == 0) {
        current = readIntFromFile("power_now");
    }
    this->_current = current / 1000000.0;
    #endif
    return (this->_current);
}

double  Krell::BatteryModule::getVoltage()
{
    #ifdef __linux__
    int voltage = readIntFromFile("voltage_now");
    if (voltage == 0) {
        voltage = readIntFromFile("voltage");
    }
    this->_voltage = voltage / 1000000.0;
    #endif
    return (this->_voltage);
}
