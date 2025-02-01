/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ @ desktop-linux]
** File description:
** BatteryModule
*/

#ifndef BATTERYMODULE_HPP_
    #define BATTERYMODULE_HPP_
    #include "../AModule.hpp"

namespace Krell {

    class BatteryModule : public AModule {
        public:
            BatteryModule();
            ~BatteryModule() override;
            void update() override;
            std::vector<std::string> getRawData() const override;

        protected:
        private:
            int             _capacity;
            std::string     _status;
            double          _current;
            double          _voltage;
            std::string     _basepath;
            bool            _hadbattery;

            int readIntFromFile(const std::string& filename);
            std::string readStringFromFile(const std::string& filename);

            int getCapacity();
            std::string getStatus();
            double getCurrent();
            double getVoltage();
            std::vector<float> _batterylvlHistory;
    };
}

#endif /* !BATTERYMODULE_HPP_ */
