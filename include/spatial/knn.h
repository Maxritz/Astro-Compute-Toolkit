#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class KNN
    {
    public:
        // Brute-force k-NN search
        static std::vector<KNNResult> search(const std::vector<StarRecord> &stars, const Vec3 &query, int k);
    };

} // namespace astro
