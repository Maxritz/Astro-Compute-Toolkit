#include "../../include/io/fits_handler.h"
#include <vector>
#include <string>
#include <iostream>

// CFITSIO stub: actual functionality disabled
namespace astro
{
    std::vector<StarRecord> FITSHandler::load(const std::string &path)
    {
        (void)path;
        std::cerr << "CFITSIO not available; FITSHandler::load returning empty" << std::endl;
        return {};
    }

    bool FITSHandler::save(const std::string &path, const std::vector<StarRecord> &stars)
    {
        (void)path;
        (void)stars;
        std::cerr << "CFITSIO not available; FITSHandler::save doing nothing" << std::endl;
        return false;
    }
} // namespace astro
