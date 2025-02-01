/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** IDisplay
*/

#ifndef IDISPLAY_HPP_
    #define IDISPLAY_HPP_

    #include "IModule.hpp"
    #include <memory>

namespace Krell {
    class Core;

    class IDisplay {
        public:
            virtual ~IDisplay() = default;
            
            virtual void init(Core *core) = 0;
            virtual void cleanup() = 0;
            virtual void refresh() = 0;
            virtual void draw(const std::vector<std::shared_ptr<IModule>>& modules) = 0;
            virtual void handleEvents(Core *core) = 0;
    };
}

#endif /* !IDISPLAY_HPP_ */
