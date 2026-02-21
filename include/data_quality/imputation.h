#pragma once
#include <vector>

namespace astro
{

    class Imputation
    {
    public:
        static std::vector<double> median(const std::vector<double> &data);
    };

}