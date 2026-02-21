#pragma once
#include <string>
#include <vector>
#include "../core/types.h"

namespace astro
{

    class HDF5Handler
    {
    public:
        // Loads a dataset from HDF5 file
        static std::vector<StarRecord> load(const std::string &path, const std::string &dataset);
        // Save a vector of StarRecord to HDF5
        static bool save(const std::string &path, const std::string &dataset, const std::vector<StarRecord> &stars);
    };

} // namespace astro
