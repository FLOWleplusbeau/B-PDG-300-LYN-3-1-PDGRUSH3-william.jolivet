/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SoundModule
*/

#ifndef SOUNDMODULE_HPP_
#define SOUNDMODULE_HPP_

#include "../AModule.hpp"
#include <string>
#include <vector>

namespace Krell {
    class SoundModule : public AModule {
        public:
            SoundModule();
            ~SoundModule() override;

            void update() override;
            std::vector<std::string> getRawData() const override;
            int getVolume() const;
            std::string getDevice() const;

        protected:
        private:
            int _volume;
            std::string _device;

            void updateSoundInfo();
            void updateDeviceInfo();
    };
}

#endif /* !SOUNDMODULE_HPP_ */
