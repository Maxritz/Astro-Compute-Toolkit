#pragma once
#include <vector>

namespace astro
{

    class Deconvolution
    {
    public:
        // simple CLEAN: subtract peak scaled PSF iteratively
        static std::vector<std::vector<double>> clean(const std::vector<std::vector<double>> &image,
                                                      const std::vector<std::vector<double>> &psf,
                                                      int iterations,
                                                      double gain = 0.1);
    };

}