#include "../../include/io/votable_handler.h"
#include <vector>
#include <string>
#include <iostream>

// libxml2 stub
namespace astro
{
    std::vector<StarRecord> VOTableHandler::load(const std::string &path)
    {
        (void)path;
        std::cerr << "libxml2 not available; VOTableHandler::load returning empty" << std::endl;
        return {};
    }
} // namespace astro
