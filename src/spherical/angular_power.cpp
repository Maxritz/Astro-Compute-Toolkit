#include "../../include/spherical/angular_power.h"

namespace astro
{

    std::vector<double> AngularPower::compute(const std::vector<std::vector<std::complex<double>>> &alm)
    {
        int lmax = alm.size() - 1;
        std::vector<double> Cl(lmax + 1);
        for (int l = 0; l <= lmax; ++l)
        {
            double sum = 0;
            int mmax = alm[l].size() - 1;
            for (int m = 0; m <= mmax; ++m)
            {
                sum += std::norm(alm[l][m]);
            }
            Cl[l] = sum / (2 * l + 1);
        }
        return Cl;
    }

} // namespace astro
