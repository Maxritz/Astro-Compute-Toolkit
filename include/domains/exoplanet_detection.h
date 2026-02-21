#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class ExoplanetDetection
    {
    public:
        static std::vector<StarRecord> search_transit(const std::vector<StarRecord> &stars);
    };

}