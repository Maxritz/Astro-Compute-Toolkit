#include "../../include/hydro/sph.h"
#include <cmath>

namespace astro
{

    std::vector<Vec3> SPH::compute_forces(const std::vector<Vec3> &pos,
                                          const std::vector<Vec3> &vel,
                                          const std::vector<double> &masses,
                                          const std::vector<double> &density,
                                          const std::vector<double> &pressure,
                                          double h)
    {
        size_t n = pos.size();
        std::vector<Vec3> acc(n, {0, 0, 0});
        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = 0; j < n; ++j)
            {
                if (i == j)
                    continue;
                Vec3 dr{pos[i].x - pos[j].x, pos[i].y - pos[j].y, pos[i].z - pos[j].z};
                double r2 = dr.x * dr.x + dr.y * dr.y + dr.z * dr.z;
                double r = sqrt(r2);
                if (r > h)
                    continue;
                double coef = -45.0 / (M_PI * pow(h, 6)) * pow(h - r, 2);
                double pij = pressure[i] / (density[i] * density[i]) + pressure[j] / (density[j] * density[j]);
                acc[i].x += -masses[j] * pij * coef * dr.x;
                acc[i].y += -masses[j] * pij * coef * dr.y;
                acc[i].z += -masses[j] * pij * coef * dr.z;
            }
        }
        return acc;
    }

} // namespace astro
