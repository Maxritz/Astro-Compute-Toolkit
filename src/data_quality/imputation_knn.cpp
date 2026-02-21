#include "../../include/data_quality/imputation.h"
#include <algorithm>
#include <cmath>

namespace astro
{

    std::vector<double> Imputation::median(const std::vector<double> &data)
    {
        std::vector<double> d = data;
        std::vector<double> out(data.size());
        for (size_t i = 0; i < data.size(); ++i)
        {
            d[i] = data[i];
        }
        std::vector<double> sorted = d;
        std::sort(sorted.begin(), sorted.end());
        double med = sorted[sorted.size() / 2];
        for (size_t i = 0; i < data.size(); ++i)
        {
            if (std::isnan(data[i]))
                out[i] = med;
            else
                out[i] = data[i];
        }
        return out;
    }

}