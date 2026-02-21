#include "../../include/backends/cpu_fallback.h"
#include "../../include/spatial/knn.h"

namespace astro
{

    std::vector<KNNResult> CPUFallback::search(const std::vector<StarRecord> &stars,
                                               const Vec3 &query,
                                               int k)
    {
        return KNN::search(stars, query, k);
    }

}