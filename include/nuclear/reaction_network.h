#pragma once
#include <vector>

namespace astro
{

    class ReactionNetwork
    {
    public:
        // simple linear ODE: dY/dt = A*Y
        static std::vector<double> step(const std::vector<double> &Y, const std::vector<std::vector<double>> &A, double dt);
    };

}