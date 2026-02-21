#include "../../include/signal/correlation.h"

namespace astro
{

    std::vector<double> Correlation::autocorrelation(const std::vector<double> &x)
    {
        int n = x.size();
        std::vector<double> ac(n);
        for (int lag = 0; lag < n; ++lag)
        {
            double sum = 0;
            for (int i = 0; i < n - lag; ++i)
                sum += x[i] * x[i + lag];
            ac[lag] = sum / (n - lag);
        }
        return ac;
    }

    std::vector<double> Correlation::crosscorrelation(const std::vector<double> &x, const std::vector<double> &y)
    {
        int n = x.size();
        std::vector<double> cc(n);
        for (int lag = 0; lag < n; ++lag)
        {
            double sum = 0;
            for (int i = 0; i < n - lag; ++i)
                sum += x[i] * y[i + lag];
            cc[lag] = sum / (n - lag);
        }
        return cc;
    }

} // namespace astro
