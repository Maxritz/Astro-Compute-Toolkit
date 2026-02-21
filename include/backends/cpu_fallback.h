#pragma once
#include "backend_base.h"

namespace astro
{

    class CPUFallback : public Backend
    {
    public:
        std::vector<KNNResult> search(const std::vector<StarRecord> &stars,
                                      const Vec3 &query,
                                      int k) override;
    };

}