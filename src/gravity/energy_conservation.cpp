#include "../../include/gravity/energy_conservation.h"
#include <cmath>

namespace astro
{

    double Energy::kinetic(const std::vector<Vec3> &vel, const std::vector<double> &masses)
    {
        double E = 0;
        for (size_t i = 0; i < vel.size(); ++i)
        {
            double v2 = vel[i].x * vel[i].x + vel[i].y * vel[i].y + vel[i].z * vel[i].z;
            E += 0.5 * masses[i] * v2;
        }
        return E;
    }

    double Energy::potential(const std::vector<Vec3> &pos, const std::vector<double> &masses, double G)
    {
        double U = 0;
        size_t n = pos.size();
        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = i + 1; j < n; ++j)
            {
                double dx = pos[i].x - pos[j].x;
                double dy = pos[i].y - pos[j].y;
                double dz = pos[i].z - pos[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz + 1e-12);
                U -= G * masses[i] * masses[j] / r;
            }
        }
        return U;
    }

    double Energy::total(const std::vector<Vec3> &pos, const std::vector<Vec3> &vel, const std::vector<double> &masses, double G)
    {
        return kinetic(vel, masses) + potential(pos, masses, G);
    }

} // namespace astro
