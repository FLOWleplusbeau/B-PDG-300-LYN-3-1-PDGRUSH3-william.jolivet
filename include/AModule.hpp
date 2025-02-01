/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** AModule
*/

#ifndef AMODULE_HPP_
#define AMODULE_HPP_

#include <string>
#include <vector>
#include <memory>
#include "IModule.hpp"
#include "displays/AGraphics.hpp"

namespace Krell {
    class AModule: virtual public IModule {
        public:
            AModule();
            AModule(std::string name);
            AModule(bool enable, std::string name);
            virtual ~AModule();

            virtual void update();
            virtual std::string getName() const;
            virtual std::vector<std::string> getRawData() const;
            virtual std::vector<std::shared_ptr<AGraphics>> getGraphics();
            virtual bool isEnabled() const;
            virtual void setEnabled(bool state);

        protected:
            bool _enabled;
            std::string _name;
            std::vector<std::shared_ptr<AGraphics>> _graphics;
    };
}

#endif