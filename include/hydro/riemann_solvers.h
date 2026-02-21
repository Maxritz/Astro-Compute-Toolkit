#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class Riemann
    {
    public:
        struct State
        {
            double density, velocity, pressure;
        };
        struct Flux
        {
            double density, momentum, energy;
        };
        // HLLC solver for 1D
        static Flux hllc(const State &left, const State &right, double gamma = 1.4);
    };

} // namespace astro
