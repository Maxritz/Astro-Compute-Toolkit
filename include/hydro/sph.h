#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class SPH
    {
    public:
        // compute densities for particles using simple smoothing kernel
        static std::vector<double> compute_density(const std::vector<Vec3> &pos, const std::vector<double> &masses, double h);
        // compute pressure force acceleration
        static std::vector<Vec3> compute_forces(const std::vector<Vec3> &pos,
                                                const std::vector<Vec3> &vel,
                                                const std::vector<double> &masses,
                                                const std::vector<double> &density,
                                                const std::vector<double> &pressure,
                                                double h);
    };

} // namespace astro
