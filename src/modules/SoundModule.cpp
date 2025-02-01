/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SoundModule
*/

#include "../../include/modules/SoundModule.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>

namespace Krell {
    SoundModule::SoundModule()
        : AModule(true, "Sound"), _volume(0), _device("default")
    {
        update();
    }

    SoundModule::~SoundModule()
    {
    }

    void SoundModule::update()
    {
        updateSoundInfo();
    }

    void SoundModule::updateSoundInfo()
    {
        FILE* pipe = popen("amixer get Master | grep -o '[0-9]*%' | head -1", "r");
        if (!pipe)
            return;

        char buffer[128];
        std::string result = "";
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
            result += buffer;
        pclose(pipe);

        result.pop_back();
        _volume = std::stoi(result);
    }

    std::vector<std::string> SoundModule::getRawData() const
    {
        std::vector<std::string> data;
        data.push_back("Device: " + _device);
        data.push_back("Volume: " + std::to_string(_volume) + "%");
        return data;
    }

    int SoundModule::getVolume() const
    {
        return this->_volume;
    }

    std::string SoundModule::getDevice() const
    {
        return this->_device;
    }
}