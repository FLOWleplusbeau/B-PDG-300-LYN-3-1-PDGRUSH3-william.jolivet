/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** ColorManager
*/

#ifndef COLORMANAGER_HPP_
    #define COLORMANAGER_HPP_

namespace Krell {
    class ColorManager {
        public:
            enum ColorPairs {
                HEADER_PAIR = 1,
                NORMAL_PAIR = 2,
                HIGHLIGHT_PAIR = 3,
                BORDER_PAIR = 4
            };

            static void initialize();
    };
}
#endif
