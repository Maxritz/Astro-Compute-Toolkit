#include "../../include/gravity/post_newtonian.h"
#include <cmath>

namespace astro
{

    void PostNewtonian::compute_accelerations(const std::vector<Vec3> &pos,
                                              const std::vector<Vec3> &vel,
                                              const std::vector<double> &masses,
                                              std::vector<Vec3> &acc,
                                              double G,
                                              double c)
    {
        size_t n = pos.size();
        acc.assign(n, {0, 0, 0});
        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = 0; j < n; ++j)
            {
                if (i == j)
                    continue;
                Vec3 rij{pos[j].x - pos[i].x, pos[j].y - pos[i].y, pos[j].z - pos[i].z};
                double r2 = rij.x * rij.x + rij.y * rij.y + rij.z * rij.z + 1e-12;
                double r = sqrt(r2);
                double mu = G * (masses[i] + masses[j]);
                // Newtonian component
                double invr3 = 1.0 / (r2 * r);
                acc[i].x += G * masses[j] * rij.x * invr3;
                acc[i].y += G * masses[j] * rij.y * invr3;
                acc[i].z += G * masses[j] * rij.z * invr3;
                // 1PN correction (Schwarzschild-like for two-body)
                double v2 = vel[i].x * vel[i].x + vel[i].y * vel[i].y + vel[i].z * vel[i].z;
                double vp = vel[i].x * rij.x + vel[i].y * rij.y + vel[i].z * rij.z;
                double factor = G * masses[j] / (c * c * r2);
                acc[i].x += factor * ((4 * G * masses[j] / r - v2) * rij.x + 4 * vp * vel[i].x);
                acc[i].y += factor * ((4 * G * masses[j] / r - v2) * rij.y + 4 * vp * vel[i].y);
                acc[i].z += factor * ((4 * G * masses[j] / r - v2) * rij.z + 4 * vp * vel[i].z);
            }
        }
    }

} // namespace astro
