#pragma once
#include <cmath>

namespace astro
{

    class Parallax
    {
    public:
        // Returns distance in parsecs from parallax in milliarcseconds
        static double mas_to_parsec(double parallax_mas)
        {
            return parallax_mas > 0 ? 1000.0 / parallax_mas : 0.0;
        }
        // Returns parallax in mas from distance in parsecs
        static double parsec_to_mas(double distance_pc)
        {
            return distance_pc > 0 ? 1000.0 / distance_pc : 0.0;
        }
    };

} // namespace astro
