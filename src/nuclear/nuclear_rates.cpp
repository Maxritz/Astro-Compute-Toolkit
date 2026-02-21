#include "../../include/nuclear/nuclear_rates.h"
#include <cmath>

namespace astro
{

    // simple approximation: rate ~ T9^5

    double NuclearRates::rate(double T9)
    {
        return pow(T9, 5);
    }

}