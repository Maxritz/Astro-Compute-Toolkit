#include "../../include/ml/feature_extraction.h"
#include <cmath>

namespace astro
{

    std::vector<double> FeatureExtraction::mean_std(const std::vector<double> &data)
    {
        double sum = 0;
        for (double v : data)
            sum += v;
        double mean = sum / data.size();
        double var = 0;
        for (double v : data)
            var += (v - mean) * (v - mean);
        double sd = sqrt(var / data.size());
        return {mean, sd};
    }

}