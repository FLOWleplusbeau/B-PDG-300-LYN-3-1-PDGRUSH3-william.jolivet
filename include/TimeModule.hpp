/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** TimeModule
*/

#ifndef TIMEMODULE_HPP_
    #define TIMEMODULE_HPP_
    #include "IMonitorModule.hpp"

class TimeModule : public IMonitorModule {
    public:
        TimeModule();
        ~TimeModule();
        void update() override;
        std::string getRawData() const override;

    protected:
    private:
        std::string     _currentTime;
};

#endif /* !TIMEMODULE_HPP_ */
