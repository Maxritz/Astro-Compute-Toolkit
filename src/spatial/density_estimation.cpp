#include "../../include/spatial/density_estimation.h"
#include <cmath>

namespace astro
{

    double KDE::estimate(const std::vector<Vec3> &points, const Vec3 &query, double bandwidth)
    {
        double sum = 0.0;
        double norm = 1.0 / (std::pow(2 * M_PI, 1.5) * std::pow(bandwidth, 3) * points.size());
        double bw2 = bandwidth * bandwidth;
        for (const auto &p : points)
        {
            double dx = p.x - query.x, dy = p.y - query.y, dz = p.z - query.z;
            double d2 = dx * dx + dy * dy + dz * dz;
            sum += std::exp(-0.5 * d2 / bw2);
        }
        return norm * sum;
    }

} // namespace astro
