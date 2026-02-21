#include "../../include/spherical/spherical_harmonics.h"
#include <cmath>

namespace astro
{

    static double factorial(int n)
    {
        double f = 1;
        for (int i = 2; i <= n; ++i)
            f *= i;
        return f;
    }

    static double P_lm(int l, int m, double x)
    {
        // associated Legendre via recursion
        double pmm = 1.0;
        if (m > 0)
        {
            double somx2 = sqrt((1 - x) * (1 + x));
            double fact = 1.0;
            for (int i = 1; i <= m; ++i)
            {
                pmm *= -fact * somx2;
                fact += 2.0;
            }
        }
        if (l == m)
            return pmm;
        double pmmp1 = x * (2 * m + 1) * pmm;
        if (l == m + 1)
            return pmmp1;
        double pll;
        for (int ll = m + 2; ll <= l; ++ll)
        {
            pll = ((2 * ll - 1) * x * pmmp1 - (ll + m - 1) * pmm) / (ll - m);
            pmm = pmmp1;
            pmmp1 = pll;
        }
        return pmmp1;
    }

    std::complex<double> SphericalHarmonics::Ylm(int l, int m, double theta, double phi)
    {
        double m_abs = std::abs(m);
        double leg = P_lm(l, m_abs, cos(theta));
        double norm = sqrt(((2 * l + 1) / (4 * M_PI)) * (factorial(l - m_abs) / factorial(l + m_abs)));
        std::complex<double> phase = std::polar(1.0, m * phi);
        if (m < 0)
        {
            return norm * leg * phase * pow(-1.0, m_abs) * factorial(l - m_abs) / factorial(l + m_abs);
        }
        return norm * leg * phase;
    }

} // namespace astro
