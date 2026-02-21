#include "../../include/data_quality/outlier_detection.h"
#include <cmath>

namespace astro
{

    std::vector<int> OutlierDetection::z_score(const std::vector<double> &data, double threshold)
    {
        int n = data.size();
        double mean = 0;
        for (double v : data)
            mean += v;
        mean /= n;
        double var = 0;
        for (double v : data)
            var += (v - mean) * (v - mean);
        var /= n;
        double sd = sqrt(var);
        std::vector<int> out(n);
        for (int i = 0; i < n; ++i)
        {
            out[i] = (std::abs(data[i] - mean) / sd > threshold) ? 1 : 0;
        }
        return out;
    }

}