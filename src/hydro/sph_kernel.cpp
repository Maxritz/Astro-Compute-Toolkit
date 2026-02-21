#include "../../include/hydro/sph.h"
#include <cmath>

namespace astro
{

    static double kernel_poly6(double r, double h)
    {
        if (r < 0 || r > h)
            return 0.0;
        double x = (h * h - r * r);
        return 315.0 / (64.0 * M_PI * pow(h, 9)) * x * x * x;
    }

    static Vec3 grad_spiky(double r, const Vec3 &dr, double h)
    {
        double dist = sqrt(r);
        if (dist <= 0 || dist > h)
            return {0, 0, 0};
        double coef = -45.0 / (M_PI * pow(h, 6)) * pow(h - dist, 2) / dist;
        return {coef * dr.x, coef * dr.y, coef * dr.z};
    }

} // namespace astro
