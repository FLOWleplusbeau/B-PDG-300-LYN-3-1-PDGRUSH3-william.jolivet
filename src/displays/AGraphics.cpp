/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** AGraphics
*/

#include "../../include/displays/AGraphics.hpp"


namespace Krell {
    void AGraphics::setTitle(const std::string& title) {
        this->title = title;
    }

    void AGraphics::updateData(const std::vector<float>& newData) {
        this->data = newData;
    }
}