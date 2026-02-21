#pragma once
#include <vector>
#include "../core/types.h"

namespace astro
{

    class TransientAstronomy
    {
    public:
        static std::vector<StarRecord> find_transients(const std::vector<StarRecord> &catalog);
    };

}