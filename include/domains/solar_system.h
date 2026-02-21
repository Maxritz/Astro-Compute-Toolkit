#pragma once
#include "../core/types.h"

namespace astro
{

    class SolarSystem
    {
    public:
        static Vec3 get_planet_position(int planet_index, double jd);
    };

}