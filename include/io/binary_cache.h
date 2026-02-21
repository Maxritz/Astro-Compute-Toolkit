#pragma once
#include <string>
#include <vector>
#include "../core/types.h"

namespace astro
{

    class BinaryCache
    {
    public:
        static bool save(const std::string &path, const std::vector<StarRecord> &stars);
        static std::vector<StarRecord> load(const std::string &path);
    };

} // namespace astro
