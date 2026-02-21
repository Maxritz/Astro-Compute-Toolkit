#include "../../include/spatial/clustering.h"
#include <vector>
#include <cmath>

namespace astro
{

    static double dist2(const Vec3 &a, const Vec3 &b)
    {
        double dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
        return dx * dx + dy * dy + dz * dz;
    }

    std::vector<int> DBSCAN::fit(const std::vector<Vec3> &points, double eps, int min_samples)
    {
        int n = (int)points.size();
        std::vector<int> labels(n, -1);
        int cluster = 0;
        std::vector<bool> visited(n, false);
        double eps2 = eps * eps;
        for (int i = 0; i < n; ++i)
        {
            if (visited[i])
                continue;
            visited[i] = true;
            std::vector<int> neighbors;
            for (int j = 0; j < n; ++j)
                if (dist2(points[i], points[j]) <= eps2)
                    neighbors.push_back(j);
            if ((int)neighbors.size() < min_samples)
            {
                labels[i] = -1; // noise
                continue;
            }
            labels[i] = cluster;
            for (size_t k = 0; k < neighbors.size(); ++k)
            {
                int j = neighbors[k];
                if (!visited[j])
                {
                    visited[j] = true;
                    std::vector<int> n2;
                    for (int m = 0; m < n; ++m)
                        if (dist2(points[j], points[m]) <= eps2)
                            n2.push_back(m);
                    if ((int)n2.size() >= min_samples)
                        neighbors.insert(neighbors.end(), n2.begin(), n2.end());
                }
                if (labels[j] == -1)
                    labels[j] = cluster;
            }
            ++cluster;
        }
        return labels;
    }

} // namespace astro
