#pragma once
#include <vector>

namespace astro
{

    class QualityMetrics
    {
    public:
        static double mean(const std::vector<double> &data);
        static double stddev(const std::vector<double> &data);
    };

}