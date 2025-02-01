/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** TemperatureModule
*/

#ifndef TEMPERATUREMODULE_HPP_
#define TEMPERATUREMODULE_HPP_

#include "../AModule.hpp"
#include <string>
#include <vector>

namespace Krell {
    class TemperatureModule : public AModule {
        public:
            TemperatureModule();
            ~TemperatureModule() override;

            void update() override;
            std::vector<std::string> getRawData() const override;
            float getTemp() const;
            double getCPUtemp() const;

        protected:
        private:
            float _temp;
            double _cpuTemp;

            void updateTemperatureInfo();
            void updateCPUTemperature();
    };
}

#endif /* !TEMPERATUREMODULE_HPP_ */
