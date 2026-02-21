#include "../../include/spatial/crossmatch.h"
#include <cmath>

namespace astro
{

    std::vector<std::pair<int, int>> CrossMatch::match(const std::vector<StarRecord> &stars_a, const std::vector<StarRecord> &stars_b, double radius)
    {
        std::vector<std::pair<int, int>> matches;
        double r2 = radius * radius;
        for (int i = 0; i < (int)stars_a.size(); ++i)
        {
            for (int j = 0; j < (int)stars_b.size(); ++j)
            {
                double dx = stars_a[i].pos.x - stars_b[j].pos.x;
                double dy = stars_a[i].pos.y - stars_b[j].pos.y;
                double dz = stars_a[i].pos.z - stars_b[j].pos.z;
                double d2 = dx * dx + dy * dy + dz * dz;
                if (d2 <= r2)
                    matches.emplace_back(i, j);
            }
        }
        return matches;
    }

} // namespace astro
