#include <iostream>
#include <vector>
#include "../../include/io/csv_loader.h"
#include "../../include/imaging/radio_imaging.h"

int main(int argc, char **argv)
{
    using namespace astro;
    if (argc < 2)
    {
        std::cerr << "Usage: radio_image <stars.csv>" << std::endl;
        return 1;
    }
    auto stars = CSVLoader::load(argv[1]);
    std::cout << "---------------------------------------\n";
    std::cout << "| Radio Image Tool |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Intended to generate radio images from star catalogs.\n";
    std::cout << "| Currently, it reports the number of stars loaded.\n";
    std::cout << "---------------------------------------\n";
    // temporary behaviour: no uv data, just report star count
    std::vector<std::vector<std::complex<double>>> uv;
    if (uv.empty())
    {
        std::cout << "stars=" << stars.size() << " (no uv data)\n";
    }
    else
    {
        auto img = RadioImaging::grid_to_image(uv);
        std::cout << "stars=" << stars.size() << " image size=" << img.size() << "x" << (img.empty() ? 0 : img[0].size()) << std::endl;
    }
    return 0;
}