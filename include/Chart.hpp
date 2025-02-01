/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** Chart
*/

#ifndef CHART_HPP_
    #define CHART_HPP_

    #include <vector>
    #include <string>

namespace Krell {
    class Chart {
        public:
            Chart(const std::vector<float>& data, const std::string& title);
            const std::vector<float>& getData() const;
            const std::string& getTitle() const;

        private:
            std::vector<float> _data;
            std::string _title;
    };
}

#endif /* !CHART_HPP_ */