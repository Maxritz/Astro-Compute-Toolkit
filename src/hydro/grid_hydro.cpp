#include "../../include/hydro/grid_hydro.h"
#include <cmath>

namespace astro
{

    void GridHydro::euler_step(std::vector<Cell> &cells, double dx, double dt, double gamma)
    {
        int N = cells.size();
        if (N < 3)
            return;
        auto flux = [&](const Cell &c)
        {
            Cell f;
            double u = c.momentum_x / c.density;
            double p = (gamma - 1) * (c.energy - 0.5 * c.density * u * u);
            f.density = c.momentum_x;
            f.momentum_x = c.momentum_x * u + p;
            f.momentum_y = c.momentum_y * u;
            f.momentum_z = c.momentum_z * u;
            f.energy = u * (c.energy + p);
            return f;
        };
        std::vector<Cell> newcells = cells;
        for (int i = 1; i < N - 1; ++i)
        {
            Cell fL = flux(cells[i - 1]);
            Cell fR = flux(cells[i]);
            newcells[i].density = cells[i].density - dt / dx * (fR.density - fL.density);
            newcells[i].momentum_x = cells[i].momentum_x - dt / dx * (fR.momentum_x - fL.momentum_x);
            newcells[i].momentum_y = cells[i].momentum_y - dt / dx * (fR.momentum_y - fL.momentum_y);
            newcells[i].momentum_z = cells[i].momentum_z - dt / dx * (fR.momentum_z - fL.momentum_z);
            newcells[i].energy = cells[i].energy - dt / dx * (fR.energy - fL.energy);
        }
        cells.swap(newcells);
    }

} // namespace astro
