#include "../../include/imaging/calibration.h"

namespace astro
{

    void Calibration::apply_gain(std::vector<std::vector<double>> &image, double gain)
    {
        for (auto &row : image)
            for (auto &v : row)
                v *= gain;
    }

    void Calibration::apply_bias(std::vector<std::vector<double>> &image, double bias)
    {
        for (auto &row : image)
            for (auto &v : row)
                v += bias;
    }

} // namespace astro
