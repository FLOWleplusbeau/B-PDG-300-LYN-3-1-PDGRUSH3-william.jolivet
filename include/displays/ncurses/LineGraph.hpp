/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ Container @ desktop-linux]
** File description:
** LineGraph
*/

#ifndef LINEGRAPH_HPP_
#define LINEGRAPH_HPP_
    #include "../AGraphics.hpp"

namespace Krell {
    class LineGraph : public AGraphics {
        public:
            static constexpr int HEIGHT = 2;

            LineGraph(const std::string& title = "");
            void draw(WINDOW* window, int& currentY) const override;
            void drawTitle(WINDOW* window, int& currentY) const;
    };
}
#endif /* !LINEGRAPH_HPP_ */
