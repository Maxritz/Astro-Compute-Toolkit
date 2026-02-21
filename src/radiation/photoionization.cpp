#include "../../include/radiation/photoionization.h"
#include <cmath>

namespace astro
{

    double PhotoIonization::cross_section(double frequency)
    {
        constexpr double nu0 = 3.28805e15; // Hz (13.6 eV)
        constexpr double sigma0 = 6.3e-18; // cm^2
        if (frequency < nu0)
            return 0;
        return sigma0 * std::pow(frequency / nu0, -3.0);
    }

} // namespace astro
