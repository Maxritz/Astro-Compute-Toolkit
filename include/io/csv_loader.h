#pragma once

#include <string>
#include <vector>
#include "../core/types.h"

namespace astro
{

    class CSVLoader
    {
    public:
        // Load a CSV with columns: id,x,y,z,mag (header optional)
        static std::vector<StarRecord> load(const std::string &path);
    };

} // namespace astro
