#pragma once
#include <vector>
#include <complex>

namespace astro
{

    class AngularPower
    {
    public:
        // compute C_l from a map of spherical harmonics coefficients a_lm
        static std::vector<double> compute(const std::vector<std::vector<std::complex<double>>> &alm);
    };

}