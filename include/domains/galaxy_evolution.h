#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class GalaxyEvolution
    {
    public:
        static void step(std::vector<StarRecord> &stars, double dt);
    };

}