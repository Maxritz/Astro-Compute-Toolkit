#pragma once

namespace astro
{

    class PrecisionControl
    {
    public:
        static void set_level(int level);
        static int get_level();
        // a small epsilon scaled by precision level
        static double epsilon();
    };

} // namespace astro
