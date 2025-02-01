/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** Chart
*/

#include "../include/displays/Chart.hpp"

namespace Krell {
    Chart::Chart(const std::vector<float>& data, const std::string& title)
        : _data(data), _title(title) {}

    const std::vector<float>& Chart::getData() const {
        return this->_data;
    }

    const std::string& Chart::getTitle() const {
        return this->_title;
    }
}
