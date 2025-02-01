/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ Container @ desktop-linux]
** File description:
** AxisGraph
*/

#ifndef AXISGRAPH_HPP_
    #define AXISGRAPH_HPP_
    #include "../IGraphics.hpp"

namespace Krell {
    class AxisGraph : public IGraphics {
        private:
            static constexpr int HEIGHT = 10;

        public:
            AxisGraph(const std::string& title = "") { this->title = title; }
            void draw(WINDOW* window, int& currentY) const override;
            static constexpr int getHeight() { return HEIGHT; }
    };
}


#endif /* !AXISGRAPH_HPP_ */
