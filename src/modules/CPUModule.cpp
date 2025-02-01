/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** CPUModule
*/

#include "../../include/modules/CPUModule.hpp"

namespace Krell {
    CPUModule::CPUModule() : _enabled(true), _cpuUsageHistory({0}) {
        update();
    }

    void CPUModule::update() {
        fetchCPUUsage();
    }

    std::vector<std::string> CPUModule::getRawData() const {
        std::vector<std::string> data;
        for (const auto& usage : _cpuUsageHistory) {
            data.push_back("CPU Usage: " + std::to_string(usage) + "%");
        }
        return data;
    }

    std::vector<float> CPUModule::getCPUUsage() const {
        return std::vector<float>(_cpuUsageHistory.begin(), _cpuUsageHistory.end());
    }

    void CPUModule::fetchCPUUsage() {
        for (size_t i = 0; i < _cpuUsageHistory.size(); ++i) {
            _cpuUsageHistory[i] = static_cast<float>(rand() % 100); // Replace with actual CPU usage fetching logic
        }
    }
}