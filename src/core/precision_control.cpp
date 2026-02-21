#include "../../include/core/precision_control.h"
#include <cmath> // for std::pow

namespace astro
{

    static int g_precision_level = 50; // default 1-100

    void PrecisionControl::set_level(int level)
    {
        if (level < 1)
            level = 1;
        if (level > 100)
            level = 100;
        g_precision_level = level;
    }

    int PrecisionControl::get_level()
    {
        return g_precision_level;
    }

    double PrecisionControl::epsilon()
    {
        // map 1..100 -> 1e-2 .. 1e-12 roughly
        double t = (g_precision_level - 1) / 99.0;
        double logmin = -12.0;
        double logmax = -2.0;
        double val = std::pow(10.0, logmin + t * (logmax - logmin));
        return val;
    }

} // namespace astro
