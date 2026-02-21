#pragma once
#include <vector>

namespace astro
{

    class FeatureExtraction
    {
    public:
        static std::vector<double> mean_std(const std::vector<double> &data);
    };

}