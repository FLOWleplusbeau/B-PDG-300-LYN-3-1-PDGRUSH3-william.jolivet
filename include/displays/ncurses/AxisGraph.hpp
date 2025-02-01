/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ Container @ desktop-linux]
** File description:
** AxisGraph
*/

#ifndef AXISGRAPH_HPP_
    #define AXISGRAPH_HPP_
    #include "../AGraphics.hpp"

namespace Krell {
    class AxisGraph : public AGraphics {
        private:

        public:
            static constexpr int HEIGHT = 10;

            AxisGraph(const std::string& title = "");
            void draw(WINDOW* window, int& currentY) const override;
            void drawTitle(WINDOW* window, int& currentY) const;
    };
}


#endif /* !AXISGRAPH_HPP_ */
