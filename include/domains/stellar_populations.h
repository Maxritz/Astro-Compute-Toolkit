#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class StellarPopulations
    {
    public:
        static std::vector<StarRecord> sample_isochrone(double age_gyr, int n);
    };

}