#include "../../include/hydro/mhd.h"
#include <vector>

namespace astro
{

    std::vector<Vec3> MHD::compute_magnetic_forces(const std::vector<MHDState> &states)
    {
        size_t n = states.size();
        std::vector<Vec3> forces(n, {0, 0, 0});
        for (size_t i = 0; i < n; ++i)
        {
            // simple JxB approximate assuming constant current between neighbors
            const auto &s = states[i];
            double B2 = s.bx * s.bx + s.by * s.by + s.bz * s.bz;
            // Lorentz force density = (1/mu0) (curl B) x B, approximate 0
            // here return magnetic pressure gradient -grad(B^2/2)
            double gradBx = 0, gradBy = 0, gradBz = 0; // placeholder zero
            forces[i].x = -gradBx * B2 * 0.5;
            forces[i].y = -gradBy * B2 * 0.5;
            forces[i].z = -gradBz * B2 * 0.5;
        }
        return forces;
    }

} // namespace astro
