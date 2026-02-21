#pragma once
#include <vector>

namespace astro
{

    class Photometry
    {
    public:
        // sum pixels within radius around center
        static double aperture(const std::vector<std::vector<double>> &image, int cx, int cy, double radius);
    };

}