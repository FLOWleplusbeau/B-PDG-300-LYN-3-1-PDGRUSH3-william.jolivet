/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ Container @ desktop-linux]
** File description:
** LineGraph
*/

#ifndef LINEGRAPH_HPP_
#define LINEGRAPH_HPP_
    #include "../IGraphics.hpp"

namespace Krell {
    class LineGraph : public IGraphics {
    private:
        static constexpr int HEIGHT = 2;
    public:
        LineGraph(const std::string& title = "") { this->title = title; }
        void draw(WINDOW* window, int& currentY) const override;
        static constexpr int getHeight() { return HEIGHT; }
    };
}
#endif /* !LINEGRAPH_HPP_ */
