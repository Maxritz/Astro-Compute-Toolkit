#pragma once
#include <vector>
#include <utility>

namespace astro
{

    class Healpix
    {
    public:
        // convert (theta,phi) to pixel index for Nside power-of-two
        static int ang2pix(int nside, double theta, double phi);
        static std::pair<double, double> pix2ang(int nside, int pix);
    };

}