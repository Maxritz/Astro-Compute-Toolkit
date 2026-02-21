#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    // Ideal MHD 1D variables
    struct MHDState
    {
        double density, velocity, pressure;
        double bx, by, bz;
    };

    class MHD
    {
    public:
        // compute magneto-hydro forces (simplified)
        static std::vector<Vec3> compute_magnetic_forces(const std::vector<MHDState> &states);
    };

} // namespace astro
