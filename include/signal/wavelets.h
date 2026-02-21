#pragma once
#include <vector>

namespace astro
{

    class Wavelets
    {
    public:
        // forward Haar transform
        static std::vector<double> haar(const std::vector<double> &data);
        // inverse Haar
        static std::vector<double> inverse_haar(const std::vector<double> &coeff);
    };

}