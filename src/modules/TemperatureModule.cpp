#include "../../include/modules/TemperatureModule.hpp"
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>

namespace Krell {
    TemperatureModule::TemperatureModule()
        : AModule(true, "Temperature"), _temp(0), _cpuTemp(0)
    {
        updateTemperatureInfo();
    }

    TemperatureModule::~TemperatureModule()
    {
    }

    void TemperatureModule::update()
    {
        updateTemperatureInfo();
        updateCPUTemperature();
    }

    void TemperatureModule::updateTemperatureInfo()
    {
        std::ifstream file("/sys/class/thermal/thermal_zone0/temp");
        if (!file.is_open())
            return;

        std::string line;
        if (std::getline(file, line))
        {
            std::istringstream iss(line);
            int temp;
            iss >> temp;
            this->_temp = temp / 1000.0;
        }
        file.close();
    }

    void TemperatureModule::updateCPUTemperature() {
        std::string command = "sensors | grep 'Package id 0' | awk '{print $4}' | tr -d '+'";
        FILE* pipe = popen(command.c_str(), "r");
        if (!pipe)
            return;
        char buffer[128];
        std::string result = "";
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
            result += buffer;
        pclose(pipe);
        this->_cpuTemp = std::stod(result);
    }

    std::vector<std::string> TemperatureModule::getRawData() const
    {
        std::vector<std::string> data;

        std::ostringstream tempStream;
        tempStream.precision(2);
        tempStream << std::fixed << this->_temp;
        data.push_back("Global Temperature: " + tempStream.str() + " C");

        std::ostringstream cpuTempStream;
        cpuTempStream.precision(2);
        cpuTempStream << std::fixed << this->_cpuTemp;
        data.push_back("CPU Temperature: " + cpuTempStream.str() + " C");

        return data;
    }

    float TemperatureModule::getTemp() const
    {
        return this->_temp;
    }

    double TemperatureModule::getCPUtemp() const
    {
        return this->_cpuTemp;
    }
}
