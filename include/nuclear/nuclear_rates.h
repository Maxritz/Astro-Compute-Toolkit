#pragma once
#include <string>

namespace astro
{

    class NuclearRates
    {
    public:
        // return reaction rate for given temperature
        static double rate(double T9);
    };

}