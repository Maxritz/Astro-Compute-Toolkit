#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class KDE
    {
    public:
        // Kernel density estimate at query point
        static double estimate(const std::vector<Vec3> &points, const Vec3 &query, double bandwidth);
    };

} // namespace astro
