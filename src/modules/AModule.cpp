/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** AModule
*/

#include "../../include/AModule.hpp"

Krell::AModule::AModule() : _enabled(true), _name("undefined")
{
}

Krell::AModule::AModule(std::string name) : _enabled(true), _name(name)
{
}

Krell::AModule::AModule(bool enable, std::string name) : _enabled(enable), _name(name)
{
}

Krell::AModule::~AModule()
{
}

void Krell::AModule::update()
{
}

std::string Krell::AModule::getName() const
{
    return this->_name;
}

std::vector<std::string> Krell::AModule::getRawData() const
{
    return {};
}

std::vector<Krell::Chart> Krell::AModule::getCharts()
{
    return {};
}

bool Krell::AModule::isEnabled() const
{
    return this->_enabled;
}

void Krell::AModule::setEnabled(bool state)
{
    this->_enabled = state;
}
