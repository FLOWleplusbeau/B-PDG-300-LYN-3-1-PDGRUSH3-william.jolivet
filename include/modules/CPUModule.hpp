/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** CPUModule
*/

#ifndef CPUMODULE_HPP_
    #define CPUMODULE_HPP_

    #include "../IModule.hpp"
    #include <vector>
    #include <string>

namespace Krell {
    class CPUModule : public IModule {
        public:
            CPUModule();
            ~CPUModule() override = default;

            void update() override;
            std::string getName() const override { return "CPU Module"; }
            std::vector<std::string> getRawData() const override;
            std::vector<Chart> getCharts() override;
            bool isEnabled() const override { return _enabled; }
            void setEnabled(bool state) override { _enabled = state; }

            std::vector<float> getCPUUsage() const;

        private:
            bool _enabled;
            std::vector<float> _cpuUsageHistory;
            float _cpuUsage;

            void fetchCPUUsage();
    };
}

#endif /* !CPUMODULE_HPP_ */
