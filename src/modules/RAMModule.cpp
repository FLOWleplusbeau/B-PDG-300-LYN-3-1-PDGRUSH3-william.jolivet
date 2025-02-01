/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** RAMModule
*/

#include "../../include/modules/RAMModule.hpp"
#include <fstream>


namespace Krell {
    RAMModule::RAMModule() : AModule(true, "RAM Usage")
    {
    }

    RAMModule::~RAMModule()
    {
    }

    void RAMModule::update()
    {
        std::string token;
        std::ifstream file("/proc/meminfo");

        if (file.is_open()) {
            while (file >> token) {
                if (token == "MemTotal:") {
                    file >> token;
                    this->_total = std::stoi(token);
                } else if (token == "MemFree:") {
                    file >> token;
                    this->_free = std::stoi(token);
                } else if (token == "MemAvailable:") {
                    file >> token;
                    this->_available = std::stoi(token);
                } else if (token == "Buffers:") {
                    file >> token;
                    this->_buffers = std::stoi(token);
                } else if (token == "Cached:") {
                    file >> token;
                    this->_cached = std::stoi(token);
                }
            }
            file.close();
        }
    }

    std::vector<std::string> RAMModule::getRawData() const
    {
        return {
            "Total: " + std::to_string(this->_total),
            "Free: " + std::to_string(this->_free),
            "Available: " + std::to_string(this->_available),
            "Buffers: " + std::to_string(this->_buffers),
            "Cached: " + std::to_string(this->_cached)
        };
    }

    size_t RAMModule::getTotal() const
    {
        return this->_total;
    }

    size_t RAMModule::getFree() const
    {
        return this->_free;
    }

    size_t RAMModule::getAvailable() const
    {
        return this->_available;
    }

    size_t RAMModule::getBuffers() const
    {
        return this->_buffers;
    }
}
