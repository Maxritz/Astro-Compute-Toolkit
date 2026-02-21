#pragma once
#include <vector>

namespace astro
{

    class Correlation
    {
    public:
        static std::vector<double> autocorrelation(const std::vector<double> &x);
        static std::vector<double> crosscorrelation(const std::vector<double> &x, const std::vector<double> &y);
    };

}