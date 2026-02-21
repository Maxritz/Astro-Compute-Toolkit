#include "../../include/astrometry/proper_motion.h"
#include <cmath>

namespace astro
{

    void ProperMotionPropagator::propagate(double &ra, double &dec, const ProperMotion &pm, double epoch0, double epoch1)
    {
        double dt = epoch1 - epoch0;
        // Convert mas/yr to deg/yr, then to radians
        double dra = pm.pm_ra * dt / 3.6e6 * M_PI / 180.0;
        double ddec = pm.pm_dec * dt / 3.6e6 * M_PI / 180.0;
        ra += dra;
        dec += ddec;
    }

} // namespace astro
