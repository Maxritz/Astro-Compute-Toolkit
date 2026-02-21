#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class CrossMatch
    {
    public:
        // Returns pairs of indices (a,b) where stars_a[a] matches stars_b[b] within radius
        static std::vector<std::pair<int, int>> match(const std::vector<StarRecord> &stars_a, const std::vector<StarRecord> &stars_b, double radius);
    };

} // namespace astro
