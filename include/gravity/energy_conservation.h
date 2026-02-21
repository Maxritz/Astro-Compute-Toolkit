#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class Energy
    {
    public:
        static double kinetic(const std::vector<Vec3> &vel, const std::vector<double> &masses);
        static double potential(const std::vector<Vec3> &pos, const std::vector<double> &masses, double G = 6.67430e-11);
        static double total(const std::vector<Vec3> &pos, const std::vector<Vec3> &vel, const std::vector<double> &masses, double G = 6.67430e-11);
    };

} // namespace astro
