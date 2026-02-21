#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class Backend
    {
    public:
        virtual ~Backend() = default;
        // perform k-NN search on provided stars with query and k
        virtual std::vector<KNNResult> search(const std::vector<StarRecord> &stars,
                                              const Vec3 &query,
                                              int k) = 0;
    };

}