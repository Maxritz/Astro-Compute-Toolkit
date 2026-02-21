#pragma once
#include <vector>

namespace astro
{

    class Filtering
    {
    public:
        static std::vector<double> moving_average(const std::vector<double> &data, int window);
        static std::vector<double> matched_filter(const std::vector<double> &data, const std::vector<double> &template_signal);
    };

}