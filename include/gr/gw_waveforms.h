#pragma once
#include <vector>

namespace astro
{

    class GWWaveforms
    {
    public:
        // simple inspiral chirp: h ~ A * (t_c - t)^{-1/4} cos(phi)
        static std::vector<double> chirp(double t0, double tc, double A, double duration, double dt);
    };

}