#include "../../include/data_quality/quality_metrics.h"
#include <cmath>

namespace astro
{

    double QualityMetrics::mean(const std::vector<double> &data)
    {
        double sum = 0;
        for (double v : data)
            sum += v;
        return sum / data.size();
    }

    double QualityMetrics::stddev(const std::vector<double> &data)
    {
        double m = mean(data);
        double sum = 0;
        for (double v : data)
            sum += (v - m) * (v - m);
        return sqrt(sum / data.size());
    }

}