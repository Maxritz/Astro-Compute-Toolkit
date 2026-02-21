#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class NBodyTree
    {
    public:
        // theta: opening angle parameter
        static void compute_accelerations(const std::vector<Vec3> &positions,
                                          const std::vector<double> &masses,
                                          std::vector<Vec3> &accelerations,
                                          double theta = 0.5,
                                          double G = 6.67430e-11);
    };

} // namespace astro
