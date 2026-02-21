#pragma once
#include <vector>

namespace astro
{

    class Plot2D
    {
    public:
        static void scatter(const std::vector<double> &x, const std::vector<double> &y);
    };

}