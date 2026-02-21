#include "../../include/imaging/radio_imaging.h"
#include <complex>
#include <cmath>

namespace astro
{

    static std::vector<std::vector<std::complex<double>>> fft2d(const std::vector<std::vector<std::complex<double>>> &a)
    {
        int n = a.size();
        int m = a[0].size();
        std::vector<std::vector<std::complex<double>>> f(n, std::vector<std::complex<double>>(m));
        // naive DFT
        for (int u = 0; u < n; ++u)
        {
            for (int v = 0; v < m; ++v)
            {
                std::complex<double> sum(0, 0);
                for (int x = 0; x < n; ++x)
                {
                    for (int y = 0; y < m; ++y)
                    {
                        double ang = 2 * M_PI * (u * x / (double)n + v * y / (double)m);
                        sum += a[x][y] * std::exp(std::complex<double>(0, -ang));
                    }
                }
                f[u][v] = sum;
            }
        }
        return f;
    }

    std::vector<std::vector<double>> RadioImaging::grid_to_image(const std::vector<std::vector<std::complex<double>>> &uv)
    {
        auto im = fft2d(uv);
        int n = im.size();
        int m = im[0].size();
        std::vector<std::vector<double>> out(n, std::vector<double>(m));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                out[i][j] = std::abs(im[i][j]);
        return out;
    }

} // namespace astro
