#pragma once
#include <vector>

namespace astro
{

    class ImageSubtraction
    {
    public:
        static std::vector<std::vector<double>> subtract(const std::vector<std::vector<double>> &a,
                                                         const std::vector<std::vector<double>> &b);
    };

}