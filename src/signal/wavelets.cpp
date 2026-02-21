#include "../../include/signal/wavelets.h"

namespace astro
{

    std::vector<double> Wavelets::haar(const std::vector<double> &data)
    {
        int n = data.size();
        std::vector<double> out(n);
        if (n <= 1)
            return data;
        int half = n / 2;
        for (int i = 0; i < half; ++i)
        {
            out[i] = (data[2 * i] + data[2 * i + 1]) / sqrt(2.0);
            out[half + i] = (data[2 * i] - data[2 * i + 1]) / sqrt(2.0);
        }
        if (n % 2)
            out[n - 1] = data[n - 1];
        return out;
    }

    std::vector<double> Wavelets::inverse_haar(const std::vector<double> &coeff)
    {
        int n = coeff.size();
        std::vector<double> out(n);
        if (n <= 1)
            return coeff;
        int half = n / 2;
        for (int i = 0; i < half; ++i)
        {
            out[2 * i] = (coeff[i] + coeff[half + i]) / sqrt(2.0);
            out[2 * i + 1] = (coeff[i] - coeff[half + i]) / sqrt(2.0);
        }
        if (n % 2)
            out[n - 1] = coeff[n - 1];
        return out;
    }

} // namespace astro
