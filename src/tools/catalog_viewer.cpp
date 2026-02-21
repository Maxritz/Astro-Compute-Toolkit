#include <iostream>
#include "../../include/io/csv_loader.h"

int main(int argc, char **argv)
{
    using namespace astro;
    if (argc < 2)
    {
        std::cerr << "Usage: catalog_viewer <stars.csv>" << std::endl;
        return 1;
    }
    auto stars = CSVLoader::load(argv[1]);
    std::cout << "---------------------------------------\n";
    std::cout << "| Catalog Viewer |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| This tool displays basic information about the first few stars in the input catalog.\n";
    std::cout << "| Each line shows: star index, ID, 3D position (x,y,z), and magnitude.\n";
    std::cout << "| Example: 0: Sol (5e-06,0,0) mag=4.85\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Loaded " << stars.size() << " records |" << std::endl;
    std::cout << "---------------------------------------\n";
    for (size_t i = 0; i < std::min<size_t>(5, stars.size()); ++i)
    {
        auto &s = stars[i];
        std::cout << i << ": " << s.id << " (" << s.pos.x << "," << s.pos.y << "," << s.pos.z << ") mag=" << s.mag << std::endl;
    }
    std::cout << "---------------------------------------\n";
    return 0;
}