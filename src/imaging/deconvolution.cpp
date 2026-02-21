#include "../../include/imaging/deconvolution.h"
#include <algorithm>

namespace astro
{

    std::vector<std::vector<double>> Deconvolution::clean(const std::vector<std::vector<double>> &image,
                                                          const std::vector<std::vector<double>> &psf,
                                                          int iterations,
                                                          double gain)
    {
        int n = image.size();
        int m = image[0].size();
        auto resid = image;
        auto model = image;
        int pn = psf.size();
        int pm = psf[0].size();
        for (int it = 0; it < iterations; ++it)
        {
            // find max
            double maxval = 0;
            int maxi = 0, maxj = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < m; ++j)
                {
                    if (std::abs(resid[i][j]) > std::abs(maxval))
                    {
                        maxval = resid[i][j];
                        maxi = i;
                        maxj = j;
                    }
                }
            // subtract psf
            for (int i = 0; i < pn; ++i)
                for (int j = 0; j < pm; ++j)
                {
                    int ii = maxi + i - pn / 2;
                    int jj = maxj + j - pm / 2;
                    if (ii >= 0 && ii < n && jj >= 0 && jj < m)
                    {
                        resid[ii][jj] -= gain * maxval * psf[i][j];
                    }
                }
            model[maxi][maxj] += gain * maxval;
        }
        return model;
    }

} // namespace astro
