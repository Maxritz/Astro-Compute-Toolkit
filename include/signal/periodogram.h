#pragma once
#include <vector>

namespace astro
{

    class Periodogram
    {
    public:
        static std::vector<double> lomb_scargle(const std::vector<double> &t, const std::vector<double> &y, const std::vector<double> &freqs);
    };

}