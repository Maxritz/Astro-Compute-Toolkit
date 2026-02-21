#pragma once
#include <cmath>
#include <array>

namespace astro
{

    struct Equatorial
    {
        double ra;  // radians
        double dec; // radians
    };

    struct Galactic
    {
        double l; // radians
        double b; // radians
    };

    struct Ecliptic
    {
        double lambda; // radians
        double beta;   // radians
    };

    class Coordinates
    {
    public:
        static Galactic equatorial_to_galactic(const Equatorial &eq);
        static Equatorial galactic_to_equatorial(const Galactic &gal);
        static Ecliptic equatorial_to_ecliptic(const Equatorial &eq, double obliquity = 0.4090928 /*23.439 deg*/);
        static Equatorial ecliptic_to_equatorial(const Ecliptic &ec, double obliquity = 0.4090928);
    };

} // namespace astro
