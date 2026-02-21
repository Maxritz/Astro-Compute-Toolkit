#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class PostNewtonian
    {
    public:
        // compute 1PN acceleration corrections for particles
        static void compute_accelerations(const std::vector<Vec3> &pos,
                                          const std::vector<Vec3> &vel,
                                          const std::vector<double> &masses,
                                          std::vector<Vec3> &acc,
                                          double G = 6.67430e-11,
                                          double c = 299792458.0);
    };

} // namespace astro
