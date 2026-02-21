#pragma once
#include <vector>
#include <complex>

namespace astro
{

    class RadioImaging
    {
    public:
        // simple FFT-based imaging of visibilities (u,v) -> image
        static std::vector<std::vector<double>> grid_to_image(const std::vector<std::vector<std::complex<double>>> &uv);
    };

}