/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** AModule
*/

#include "../../include/AModule.hpp"

namespace Krell {
    AModule::AModule() : _enabled(true), _name("undefined")
    {
    }

    AModule::AModule(std::string name) : _enabled(true), _name(name)
    {
    }

    AModule::AModule(bool enable, std::string name) : _enabled(enable), _name(name)
    {
    }

    AModule::~AModule()
    {
    }

    void AModule::update()
    {
    }

    std::string AModule::getName() const
    {
        return this->_name;
    }

    std::vector<std::string> AModule::getRawData() const
    {
        return {};
    }

    std::vector<std::shared_ptr<AGraphics>> AModule::getGraphics()
    {
        return this->_graphics;
    }

    bool AModule::isEnabled() const
    {
        return this->_enabled;
    }

    void AModule::setEnabled(bool state)
    {
        this->_enabled = state;
    }
}
