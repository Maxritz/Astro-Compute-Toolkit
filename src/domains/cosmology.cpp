#include "../../include/domains/cosmology.h"

namespace astro
{

    double Cosmology::hubble_parameter(double z)
    {
        const double H0 = 70.0; // km/s/Mpc
        return H0 * (1 + z);
    }

}