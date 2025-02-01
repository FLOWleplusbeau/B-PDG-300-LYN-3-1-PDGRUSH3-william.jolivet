/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** CPUModule
*/

#include "../../include/modules/CPUModule.hpp"
#include "../../include/utils/CpuUtils.hpp"

namespace Krell {
    CPUModule::CPUModule() : _enabled(true), _cpuUsageHistory({0}) {
        update();
    }

    void CPUModule::update() {
        fetchCPUUsage();
    }

    std::vector<std::string> CPUModule::getRawData() const {
        std::vector<std::string> data;
        return data;
    }

    std::vector<Chart> CPUModule::getCharts() {
        this->_cpuUsageHistory.push_back(_cpuUsage);
        if (this->_cpuUsageHistory.size() > 32) {
            this->_cpuUsageHistory.erase(this->_cpuUsageHistory.begin());
        }
        std::string title = "CPU Usage History " + std::to_string(_cpuUsageHistory.back()) + "%";
        std::vector<Chart> charts;
        charts.emplace_back(
            this->_cpuUsageHistory,
            title
        );
        return charts;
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