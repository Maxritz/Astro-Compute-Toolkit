#include "../../include/radiation/radiative_transfer.h"
#include <random>

namespace astro
{

    void RadiativeTransfer::monte_carlo_step(std::vector<Vec3> &photons, double mean_free_path)
    {
        static std::mt19937_64 rng(12345);
        std::exponential_distribution<double> expdist(1.0 / mean_free_path);
        std::uniform_real_distribution<double> unif(0, 1);
        for (auto &p : photons)
        {
            double dist = expdist(rng);
            double theta = acos(1 - 2 * unif(rng));
            double phi = 2 * M_PI * unif(rng);
            p.x += dist * sin(theta) * cos(phi);
            p.y += dist * sin(theta) * sin(phi);
            p.z += dist * cos(theta);
        }
    }

} // namespace astro
