#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class RadiativeTransfer
    {
    public:
        // Monte Carlo photon propagation in homogeneous medium
        static void monte_carlo_step(std::vector<Vec3> &photons, double mean_free_path);
    };

} // namespace astro
