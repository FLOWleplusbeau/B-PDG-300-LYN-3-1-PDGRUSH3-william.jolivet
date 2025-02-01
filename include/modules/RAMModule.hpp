/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** RAMModule
*/

#ifndef RAMMODULE_HPP_
    #define RAMMODULE_HPP_

#include "../AModule.hpp"

namespace Krell {
    class RAMModule: public AModule {
        public:
            RAMModule();
            ~RAMModule();

            void update() override;
            std::vector<std::string> getRawData() const override;
        private:
            size_t _total;
            size_t _free;
            size_t _available;
            size_t _buffers;
            size_t _cached;
    };
}

#endif /* !RAMMODULE_HPP_ */
