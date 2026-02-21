#pragma once
#include <array>
#include <string>

namespace astro
{

    class WCS
    {
    public:
        WCS();
        bool load_header(const std::string &fits_path);
        std::array<double, 2> world_to_pixel(double ra, double dec) const;
        std::array<double, 2> pixel_to_world(double x, double y) const;

    private:
        double crval1_, crval2_, crpix1_, crpix2_, cd11_, cd12_, cd21_, cd22_;
        bool valid_ = false;
    };

} // namespace astro
