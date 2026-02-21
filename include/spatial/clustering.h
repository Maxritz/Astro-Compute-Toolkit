#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class DBSCAN
    {
    public:
        // Returns cluster labels for each point
        static std::vector<int> fit(const std::vector<Vec3> &points, double eps, int min_samples);
    };

} // namespace astro
