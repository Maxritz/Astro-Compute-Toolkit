#pragma once
#include <vector>

namespace astro
{

    class Plot3D
    {
    public:
        static void scatter(const std::vector<double> &x, const std::vector<double> &y, const std::vector<double> &z);
    };

}