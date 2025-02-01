/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** CPUModule
*/

#ifndef CPUMODULE_HPP_
    #define CPUMODULE_HPP_

    #include "AModule.hpp"
    #include "displays/ncurses/AxisGraph.hpp"
    #include <vector>
    #include <string>

namespace Krell {
    class CPUModule : public AModule {
        public:
            CPUModule();
            ~CPUModule() override = default;

            void update() override;
            std::vector<std::string> getRawData() const override;
            std::vector<float> getCPUUsage() const;

        private:
            std::vector<float> _cpuUsageHistory;
            float _cpuUsage;

            void fetchCPUUsage();
    };
}


#endif /* !CPUMODULE_HPP_ */
