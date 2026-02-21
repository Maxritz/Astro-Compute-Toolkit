#pragma once
#include "../core/types.h"
#include <vector>

namespace astro
{

    class OrbitIntegrator
    {
    public:
        // integrate using RK4 one step
        static void rk4_step(std::vector<Vec3> &pos,
                             std::vector<Vec3> &vel,
                             const std::vector<double> &masses,
                             double dt,
                             double G = 6.67430e-11);
    };

} // namespace astro
