#include "../../include/spherical/healpix.h"
#include <cmath>

namespace astro
{

    int Healpix::ang2pix(int nside, double theta, double phi)
    {
        // placeholder: simple lat-long mapping
        int ix = std::min(nside - 1, std::max(0, (int)(phi / (2 * M_PI) * nside)));
        int iy = std::min(nside - 1, std::max(0, (int)(theta / M_PI * nside)));
        return iy * nside + ix;
    }

    std::pair<double, double> Healpix::pix2ang(int nside, int pix)
    {
        int iy = pix / nside;
        int ix = pix % nside;
        double phi = (ix + 0.5) / nside * 2 * M_PI;
        double theta = (iy + 0.5) / nside * M_PI;
        return {theta, phi};
    }

} // namespace astro
