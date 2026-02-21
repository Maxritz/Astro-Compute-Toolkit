#include "../../include/gr/gw_waveforms.h"
#include <cmath>

namespace astro
{

    std::vector<double> GWWaveforms::chirp(double t0, double tc, double A, double duration, double dt)
    {
        int n = duration / dt;
        std::vector<double> h(n);
        for (int i = 0; i < n; ++i)
        {
            double t = t0 + i * dt;
            double tau = tc - t;
            if (tau <= 0)
            {
                h[i] = 0;
                continue;
            }
            double phase = -2 * pow(tau, 5.0 / 8.0);
            double amp = A * pow(tau, -1.0 / 4.0);
            h[i] = amp * cos(phase);
        }
        return h;
    }

}