#include "../../include/hydro/sph.h"
#include <cmath>

namespace astro
{

    std::vector<double> SPH::compute_density(const std::vector<Vec3> &pos, const std::vector<double> &masses, double h)
    {
        size_t n = pos.size();
        std::vector<double> rho(n, 0.0);
        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = 0; j < n; ++j)
            {
                double dx = pos[i].x - pos[j].x;
                double dy = pos[i].y - pos[j].y;
                double dz = pos[i].z - pos[j].z;
                double r2 = dx * dx + dy * dy + dz * dz;
                double r = sqrt(r2);
                double w = 315.0 / (64.0 * M_PI * pow(h, 9)) * pow(h * h - r2, 3);
                rho[i] += masses[j] * w;
            }
        }
        return rho;
    }

} // namespace astro
