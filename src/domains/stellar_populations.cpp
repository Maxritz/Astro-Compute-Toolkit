#include "../../include/domains/stellar_populations.h"

namespace astro
{

    std::vector<StarRecord> StellarPopulations::sample_isochrone(double age_gyr, int n)
    {
        std::vector<StarRecord> v;
        for (int i = 0; i < n; ++i)
        {
            StarRecord s;
            s.id = "star" + std::to_string(i);
            s.pos = {0, 0, 0};
            s.mag = 0;
            v.push_back(s);
        }
        return v;
    }

}