#include "../../include/nuclear/reaction_network.h"

namespace astro
{

    std::vector<double> ReactionNetwork::step(const std::vector<double> &Y, const std::vector<std::vector<double>> &A, double dt)
    {
        int n = Y.size();
        std::vector<double> Y2(n);
        for (int i = 0; i < n; ++i)
        {
            double sum = 0;
            for (int j = 0; j < n; ++j)
                sum += A[i][j] * Y[j];
            Y2[i] = Y[i] + dt * sum;
        }
        return Y2;
    }

}