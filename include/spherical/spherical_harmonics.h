#pragma once
#include <complex>

namespace astro
{

    class SphericalHarmonics
    {
    public:
        // compute Y_lm (theta,phi) using associated Legendre P_lm
        static std::complex<double> Ylm(int l, int m, double theta, double phi);
    };

}