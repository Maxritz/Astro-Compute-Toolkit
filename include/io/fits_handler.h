#pragma once
#include <string>
#include <vector>
#include "../core/types.h"

namespace astro
{

    class FITSHandler
    {
    public:
        // Loads a FITS table with columns: id, x, y, z, mag
        static std::vector<StarRecord> load(const std::string &path);
        // Save a vector of StarRecord to a FITS file
        static bool save(const std::string &path, const std::vector<StarRecord> &stars);
    };

} // namespace astro
