#include "../../include/spatial/knn.h"
#include <queue>
#include <cmath>

namespace astro
{

    std::vector<KNNResult> KNN::search(const std::vector<StarRecord> &stars, const Vec3 &query, int k)
    {
        using Pair = std::pair<double, int>;
        std::priority_queue<Pair> heap;
        for (int i = 0; i < (int)stars.size(); ++i)
        {
            double dx = stars[i].pos.x - query.x;
            double dy = stars[i].pos.y - query.y;
            double dz = stars[i].pos.z - query.z;
            double d2 = dx * dx + dy * dy + dz * dz;
            if ((int)heap.size() < k)
                heap.push({d2, i});
            else if (d2 < heap.top().first)
            {
                heap.pop();
                heap.push({d2, i});
            }
        }
        std::vector<KNNResult> result;
        while (!heap.empty())
        {
            result.push_back({heap.top().second, heap.top().first});
            heap.pop();
        }
        std::reverse(result.begin(), result.end());
        return result;
    }

} // namespace astro
