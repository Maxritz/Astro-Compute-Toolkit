#include "../../include/gravity/nbody_direct.h"
#include <cmath>

namespace astro
{

    void NBodyDirect::compute_accelerations(const std::vector<Vec3> &positions,
                                            const std::vector<double> &masses,
                                            std::vector<Vec3> &accelerations,
                                            double G)
    {
        size_t n = positions.size();
        accelerations.assign(n, {0, 0, 0});
        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = 0; j < n; ++j)
            {
                if (i == j)
                    continue;
                double dx = positions[j].x - positions[i].x;
                double dy = positions[j].y - positions[i].y;
                double dz = positions[j].z - positions[i].z;
                double r2 = dx * dx + dy * dy + dz * dz + 1e-12;
                double invr3 = 1.0 / (r2 * sqrt(r2));
                double factor = G * masses[j] * invr3;
                accelerations[i].x += dx * factor;
                accelerations[i].y += dy * factor;
                accelerations[i].z += dz * factor;
            }
        }
    }

} // namespace astro
