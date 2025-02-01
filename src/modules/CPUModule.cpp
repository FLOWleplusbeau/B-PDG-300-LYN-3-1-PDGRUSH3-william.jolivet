/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** CPUModule
*/

#include "../../include/modules/CPUModule.hpp"
#include "../../include/utils/CpuUtils.hpp"
#include <memory>

namespace Krell {
    CPUModule::CPUModule() : AModule(true, "CPU Module"), _cpuUsageHistory({0}) 
    {
        auto graph = std::make_shared<AxisGraph>("CPU Usage History");
        _graphics.push_back(graph);
        update();
    }

    void CPUModule::update() {
        fetchCPUUsage();
        
        _cpuUsageHistory.push_back(_cpuUsage);
        if (_cpuUsageHistory.size() > 32) {
            _cpuUsageHistory.erase(_cpuUsageHistory.begin());
        }
        if (!_graphics.empty()) {
            _graphics[0]->setTitle("CPU Usage History " + 
                std::to_string(_cpuUsageHistory.back()) + "%");
            _graphics[0]->updateData(_cpuUsageHistory);
        }
    }

    std::vector<std::string> CPUModule::getRawData() const {
        std::vector<std::string> data;
        return data;
    }

    std::vector<float> CPUModule::getCPUUsage() const {
        return _cpuUsageHistory;
    }

    void CPUModule::fetchCPUUsage() {
        try {
            auto cpuStats = CpuUtils::getCpuUsage();
            _cpuUsage = cpuStats.totalUsage;
        } catch (const std::exception& e) {
        }
    }
}