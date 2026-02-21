#pragma once
#include <cmath>

namespace astro
{

    struct ProperMotion
    {
        double pm_ra;  // mas/yr
        double pm_dec; // mas/yr
        double epoch;  // years
    };

    class ProperMotionPropagator
    {
    public:
        // Propagate RA/Dec from epoch0 to epoch1
        static void propagate(double &ra, double &dec, const ProperMotion &pm, double epoch0, double epoch1);
    };

} // namespace astro
