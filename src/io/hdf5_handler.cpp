#include "../../include/io/hdf5_handler.h"
#include <vector>
#include <string>
#include <iostream>

// HDF5 stub
namespace astro
{
    std::vector<StarRecord> HDF5Handler::load(const std::string &path, const std::string &dataset)
    {
        (void)path;
        (void)dataset;
        std::cerr << "HDF5 not available; HDF5Handler::load returning empty" << std::endl;
        return {};
    }

    bool HDF5Handler::save(const std::string &path, const std::string &dataset, const std::vector<StarRecord> &stars)
    {
        (void)path;
        (void)dataset;
        (void)stars;
        std::cerr << "HDF5 not available; HDF5Handler::save doing nothing" << std::endl;
        return false;
    }
} // namespace astro
