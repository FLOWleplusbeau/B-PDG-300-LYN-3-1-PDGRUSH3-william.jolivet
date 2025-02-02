/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** AGraphics
*/

#include "../../include/displays/AGraphics.hpp"


namespace Krell {
    AGraphics::AGraphics(GraphType type) : _type(type) {}

    void AGraphics::setTitle(const std::string& title) {
        this->title = title;
    }

    void AGraphics::updateData(const std::vector<float>& newData) {
        this->data = newData;
    }

    std::string AGraphics::getTitle() const {
        return this->title;
    }
    std::vector<float> AGraphics::getData() const {
        return this->data;
    }

    GraphType AGraphics::getType() const {
        return this->_type;
    }

}