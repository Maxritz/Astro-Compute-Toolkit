#include "../../include/imaging/photometry.h"
#include <cmath>

namespace astro
{

    double Photometry::aperture(const std::vector<std::vector<double>> &image, int cx, int cy, double radius)
    {
        int n = image.size();
        int m = image[0].size();
        double r2 = radius * radius;
        double sum = 0;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
            {
                double dx = i - cx, dy = j - cy;
                if (dx * dx + dy * dy <= r2)
                    sum += image[i][j];
            }
        return sum;
    }

} // namespace astro
