/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ Container @ desktop-linux]
** File description:
** AGraphics
*/

#ifndef AGRAPHICS_HPP_
    #define AGRAPHICS_HPP_
    #include <vector>
    #include <string>
    #include <algorithm>
    #include <ncurses.h>

namespace Krell {
    class AGraphics {
        protected:
            std::string title;
            std::vector<float> data;
            static constexpr int MARGIN = 2;
            static constexpr int WIDTH = 50;

        public:
            virtual ~AGraphics() = default;
            virtual void draw(WINDOW* window, int& currentY) const = 0;
            
            void setTitle(const std::string& title);
            void updateData(const std::vector<float>& newData);
    };
}

#endif /* !AGRAPHICS_HPP_ */
