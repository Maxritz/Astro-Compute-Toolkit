#include <iostream>
#include <string>
#include <limits>

#include "../../include/core/types.h"
#include "../../include/io/csv_loader.h"

using namespace astro;

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cout << "Usage: spatial_query <stars.csv> [qx qy qz]" << std::endl;
        return 1;
    }

    std::string path = argv[1];
    auto stars = CSVLoader::load(path);
    if (stars.empty())
    {
        std::cerr << "No stars loaded from " << path << std::endl;
        return 1;
    }
    std::cout << "---------------------------------------\n";
    std::cout << "| Spatial Query |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Finds the nearest star to the given 3D coordinates.\n";
    std::cout << "| Output shows: star ID, index, distance, and magnitude.\n";
    std::cout << "| Example: Nearest: Sol index=0 dist=5e-06 mag=4.85\n";
    std::cout << "---------------------------------------\n";

    astro::Vec3 q{0.0, 0.0, 0.0};
    if (argc >= 5)
    {
        q.x = std::stod(argv[2]);
        q.y = std::stod(argv[3]);
        q.z = std::stod(argv[4]);
    }

    int best = -1;
    double bestd2 = std::numeric_limits<double>::infinity();
    for (size_t i = 0; i < stars.size(); ++i)
    {
        double dx = stars[i].pos.x - q.x;
        double dy = stars[i].pos.y - q.y;
        double dz = stars[i].pos.z - q.z;
        double d2 = dx * dx + dy * dy + dz * dz;
        if (d2 < bestd2)
        {
            bestd2 = d2;
            best = (int)i;
        }
    }

    if (best >= 0)
    {
        auto &s = stars[best];
        std::cout << "Nearest: " << s.id << " index=" << best << " dist=" << sqrt(bestd2) << " mag=" << s.mag << std::endl;
        return 0;
    }

    return 1;
}
