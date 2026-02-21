#include "../../include/astrometry/coordinates.h"
#include <cmath>
#include <numbers>

namespace astro
{

    // IAU 1958 galactic pole (J2000):
    // use std::numbers::pi for portability
    constexpr double ra_gp = 192.85948 * std::numbers::pi / 180.0;
    constexpr double dec_gp = 27.12825 * std::numbers::pi / 180.0;
    constexpr double l_omega = 32.93192 * std::numbers::pi / 180.0;

    Galactic Coordinates::equatorial_to_galactic(const Equatorial &eq)
    {
        double sinb = sin(eq.dec) * sin(dec_gp) + cos(eq.dec) * cos(dec_gp) * cos(eq.ra - ra_gp);
        double b = asin(sinb);
        double y = sin(eq.ra - ra_gp) * cos(eq.dec);
        double x = cos(eq.dec) * sin(dec_gp) - sin(eq.dec) * cos(dec_gp) * cos(eq.ra - ra_gp);
        double l = atan2(y, x) + l_omega;
        if (l < 0)
            l += 2 * M_PI;
        if (l > 2 * M_PI)
            l -= 2 * M_PI;
        return {l, b};
    }

    Equatorial Coordinates::galactic_to_equatorial(const Galactic &gal)
    {
        // Inverse of above (approximate)
        double sin_dec = sin(gal.b) * sin(dec_gp) + cos(gal.b) * cos(dec_gp) * sin(gal.l - l_omega);
        double dec = asin(sin_dec);
        double y = cos(gal.b) * cos(gal.l - l_omega);
        double x = sin(gal.b) * cos(dec_gp) - cos(gal.b) * sin(dec_gp) * sin(gal.l - l_omega);
        double ra = atan2(y, x) + ra_gp;
        if (ra < 0)
            ra += 2 * M_PI;
        if (ra > 2 * M_PI)
            ra -= 2 * M_PI;
        return {ra, dec};
    }

    Ecliptic Coordinates::equatorial_to_ecliptic(const Equatorial &eq, double eps)
    {
        double sinb = sin(eq.dec) * cos(eps) - cos(eq.dec) * sin(eps) * sin(eq.ra);
        double beta = asin(sinb);
        double y = sin(eq.ra) * cos(eps) + tan(eq.dec) * sin(eps);
        double x = cos(eq.ra);
        double lambda = atan2(y, x);
        if (lambda < 0)
            lambda += 2 * M_PI;
        if (lambda > 2 * M_PI)
            lambda -= 2 * M_PI;
        return {lambda, beta};
    }

    Equatorial Coordinates::ecliptic_to_equatorial(const Ecliptic &ec, double eps)
    {
        double sind = sin(ec.beta) * cos(eps) + cos(ec.beta) * sin(eps) * sin(ec.lambda);
        double dec = asin(sind);
        double y = sin(ec.lambda) * cos(eps) - tan(ec.beta) * sin(eps);
        double x = cos(ec.lambda);
        double ra = atan2(y, x);
        if (ra < 0)
            ra += 2 * M_PI;
        if (ra > 2 * M_PI)
            ra -= 2 * M_PI;
        return {ra, dec};
    }

} // namespace astro
