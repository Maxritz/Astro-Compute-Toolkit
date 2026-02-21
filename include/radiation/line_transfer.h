#pragma once

namespace astro
{

    class LineTransfer
    {
    public:
        // compute optical depth over distance L for line with opacity kappa
        static double optical_depth(double kappa, double density, double L);
    };

} // namespace astro
