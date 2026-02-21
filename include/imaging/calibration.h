#pragma once
#include <vector>

namespace astro
{

    class Calibration
    {
    public:
        static void apply_gain(std::vector<std::vector<double>> &image, double gain);
        static void apply_bias(std::vector<std::vector<double>> &image, double bias);
    };

}