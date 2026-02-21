#include "../../include/signal/filtering.h"

namespace astro
{

    std::vector<double> Filtering::moving_average(const std::vector<double> &data, int window)
    {
        int n = data.size();
        std::vector<double> out(n);
        double sum = 0;
        for (int i = 0; i < n; ++i)
        {
            sum += data[i];
            if (i >= window)
                sum -= data[i - window];
            out[i] = sum / std::min(i + 1, window);
        }
        return out;
    }

    std::vector<double> Filtering::matched_filter(const std::vector<double> &data, const std::vector<double> &template_signal)
    {
        int n = data.size();
        int m = template_signal.size();
        std::vector<double> out(n, 0);
        for (int i = 0; i < n; i++)
        {
            double sum = 0;
            for (int j = 0; j < m && i + j < n; ++j)
                sum += data[i + j] * template_signal[j];
            out[i] = sum;
        }
        return out;
    }

} // namespace astro
