/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** CPUModule
*/

#include "../../include/modules/CPUModule.hpp"
#include "../../include/utils/CpuUtils.hpp"
#include "../../include/displays/ncurses/AxisGraph.hpp"
#include <memory>

namespace Krell {
    CPUModule::CPUModule() : AModule(true, "CPU Module"), _cpuUsageHistory({0})
    {
        auto graph = std::make_shared<AxisGraph>("CPU Usage History");
        this->_graphics.push_back(graph);
        update();
    }

    void CPUModule::update() {
        fetchCPUUsage();

        this->_cpuUsageHistory.push_back(this->_cpuUsage);
        if (this->_cpuUsageHistory.size() > 50) {
           this-> _cpuUsageHistory.erase(this->_cpuUsageHistory.begin());
        }
        if (!this->_graphics.empty()) {
            this->_graphics[0]->setTitle("CPU Usage History " +
                std::to_string(this->_cpuUsageHistory.back()) + "%");
            this->_graphics[0]->updateData(this->_cpuUsageHistory);
        }
    }

    std::vector<std::string> CPUModule::getRawData() const {
        std::vector<std::string> data;
        return data;
    }

    std::vector<float> CPUModule::getCPUUsage() const {
        return this->_cpuUsageHistory;
    }

    void CPUModule::fetchCPUUsage() {
        try {
            auto cpuStats = CpuUtils::getCpuUsage();
            this->_cpuUsage = cpuStats.totalUsage;
        } catch (const std::exception& e) {
        }
    }
}
