#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class ClusterDynamics
    {
    public:
        static void evolve(std::vector<StarRecord> &stars, double dt);
    };

}