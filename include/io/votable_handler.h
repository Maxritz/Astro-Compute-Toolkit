#pragma once
#include <string>
#include <vector>
#include "../core/types.h"

namespace astro
{

    class VOTableHandler
    {
    public:
        // Loads a VOTable XML file with columns: id, x, y, z, mag
        static std::vector<StarRecord> load(const std::string &path);
    };

} // namespace astro
