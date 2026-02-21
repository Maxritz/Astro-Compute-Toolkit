#pragma once

namespace astro
{

    class NeutrinoTransport
    {
    public:
        static double leakage_rate(double density, double temperature);
    };

}