#pragma once
#include <vector>

namespace astro
{

    class OutlierDetection
    {
    public:
        static std::vector<int> z_score(const std::vector<double> &data, double threshold = 3.0);
    };

}