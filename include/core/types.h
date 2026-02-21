#pragma once

#include <string>

namespace astro
{

    struct Vec3
    {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
    };

    struct StarRecord
    {
        std::string id;
        Vec3 pos;
        double mag = 0.0;
    };

    struct KNNResult
    {
        int index = -1;
        double dist2 = 0.0;
    };

} // namespace astro
