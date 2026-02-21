#include "../../include/nuclear/neutrino_transport.h"
#include <cmath>

namespace astro
{

    double NeutrinoTransport::leakage_rate(double density, double temperature)
    {
        // arbitrary formula
        return density * density * pow(temperature, 6);
    }

}