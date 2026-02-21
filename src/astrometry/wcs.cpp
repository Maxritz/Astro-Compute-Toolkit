#include "../../include/astrometry/wcs.h"
#include <cmath>
#include <iostream>

#ifdef ASTRO_HAVE_CFITSIO
#include <cfitsio/fitsio.h>
#endif

namespace astro
{

    WCS::WCS() : crval1_(0), crval2_(0), crpix1_(0), crpix2_(0), cd11_(1), cd12_(0), cd21_(0), cd22_(1), valid_(false) {}

    bool WCS::load_header(const std::string &fits_path)
    {
#ifdef ASTRO_HAVE_CFITSIO
        fitsfile *fptr;
        int status = 0;
        if (fits_open_file(&fptr, fits_path.c_str(), READONLY, &status))
            return false;
        fits_read_key(fptr, TDOUBLE, "CRVAL1", &crval1_, nullptr, &status);
        fits_read_key(fptr, TDOUBLE, "CRVAL2", &crval2_, nullptr, &status);
        fits_read_key(fptr, TDOUBLE, "CRPIX1", &crpix1_, nullptr, &status);
        fits_read_key(fptr, TDOUBLE, "CRPIX2", &crpix2_, nullptr, &status);
        fits_read_key(fptr, TDOUBLE, "CD1_1", &cd11_, nullptr, &status);
        fits_read_key(fptr, TDOUBLE, "CD1_2", &cd12_, nullptr, &status);
        fits_read_key(fptr, TDOUBLE, "CD2_1", &cd21_, nullptr, &status);
        fits_read_key(fptr, TDOUBLE, "CD2_2", &cd22_, nullptr, &status);
        fits_close_file(fptr, &status);
        valid_ = (status == 0);
        return valid_;
#else
        std::cerr << "CFITSIO not available; cannot load WCS header" << std::endl;
        return false;
#endif
    }

    std::array<double, 2> WCS::world_to_pixel(double ra, double dec) const
    {
        double dx = ra - crval1_;
        double dy = dec - crval2_;
        double x = crpix1_ + cd11_ * dx + cd12_ * dy;
        double y = crpix2_ + cd21_ * dx + cd22_ * dy;
        return {x, y};
    }

    std::array<double, 2> WCS::pixel_to_world(double x, double y) const
    {
        double dx = x - crpix1_;
        double dy = y - crpix2_;
        double det = cd11_ * cd22_ - cd12_ * cd21_;
        double dra = (cd22_ * dx - cd12_ * dy) / det;
        double ddec = (-cd21_ * dx + cd11_ * dy) / det;
        double ra = crval1_ + dra;
        double dec = crval2_ + ddec;
        return {ra, dec};
    }

} // namespace astro
