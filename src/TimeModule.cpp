/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** TimeModule
*/

#include "../include/TimeModule.hpp"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

TimeModule::TimeModule()
{
    this->_isActive = true;
}

TimeModule::~TimeModule() = default;

void TimeModule::update()
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto* timeInfo = localtime(&time);

    std::ostringstream oss;
    oss << std::setfill('0') 
        << std::setw(2) << timeInfo->tm_hour << ":"
        << std::setw(2) << timeInfo->tm_min << ":"
        << std::setw(2) << timeInfo->tm_sec;

    this->_currentTime = oss.str();
}

std::string TimeModule::getCurrentTime() const
{
    return (this->_currentTime);
}
