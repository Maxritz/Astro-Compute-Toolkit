#pragma once
#include <vector>
#include <complex>

namespace astro
{

    class FFT
    {
    public:
        static std::vector<std::complex<double>> forward(const std::vector<std::complex<double>> &input);
        static std::vector<std::complex<double>> inverse(const std::vector<std::complex<double>> &input);
    };

}