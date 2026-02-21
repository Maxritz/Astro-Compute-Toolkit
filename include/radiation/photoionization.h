#pragma once

namespace astro
{

    class PhotoIonization
    {
    public:
        // simple hydrogen cross-section ~ sigma0 (nu/nu0)^{-3}
        static double cross_section(double frequency);
    };

} // namespace astro
