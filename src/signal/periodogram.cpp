#include "../../include/signal/periodogram.h"
#include <cmath>

namespace astro
{

    std::vector<double> Periodogram::lomb_scargle(const std::vector<double> &t, const std::vector<double> &y, const std::vector<double> &freqs)
    {
        size_t N = t.size();
        std::vector<double> P(freqs.size());
        double ymean = 0;
        for (double v : y)
            ymean += v;
        ymean /= N;
        for (size_t k = 0; k < freqs.size(); ++k)
        {
            double w = 2 * M_PI * freqs[k];
            double cs = 0, ss = 0;
            for (size_t i = 0; i < N; ++i)
            {
                cs += cos(w * t[i]);
                ss += sin(w * t[i]);
            }
            double tau = atan2(ss, cs) / (2 * w);
            double cterm = 0, sterm = 0;
            double yc = 0, ys = 0;
            for (size_t i = 0; i < N; ++i)
            {
                double wt = w * (t[i] - tau);
                cterm += cos(wt) * cos(wt);
                sterm += sin(wt) * sin(wt);
                yc += (y[i] - ymean) * cos(wt);
                ys += (y[i] - ymean) * sin(wt);
            }
            P[k] = 0.5 * ((yc * yc) / cterm + (ys * ys) / sterm);
        }
        return P;
    }

} // namespace astro
