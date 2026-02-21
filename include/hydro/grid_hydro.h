#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class GridHydro
    {
    public:
        struct Cell
        {
            double density, momentum_x, momentum_y, momentum_z, energy;
        };
        // simple 1D Euler update (vector length N)
        static void euler_step(std::vector<Cell> &cells, double dx, double dt, double gamma = 1.4);
    };

} // namespace astro
