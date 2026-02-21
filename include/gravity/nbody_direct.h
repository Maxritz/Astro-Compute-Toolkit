#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class NBodyDirect
    {
    public:
        // computes accelerations for each body due to gravity (Newtonian)
        static void compute_accelerations(const std::vector<Vec3> &positions,
                                          const std::vector<double> &masses,
                                          std::vector<Vec3> &accelerations,
                                          double G = 6.67430e-11);
    };

} // namespace astro
