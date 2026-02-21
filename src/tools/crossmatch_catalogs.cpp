#include <iostream>
#include <string>
#include "../../include/spatial/crossmatch.h"
#include "../../include/io/csv_loader.h"

using namespace astro;

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        std::cerr << "Usage: crossmatch_catalogs <cat1.csv> <cat2.csv> [radius]" << std::endl;
        return 1;
    }
    double radius = 1.0;
    if (argc >= 4)
        radius = std::stod(argv[3]);
    auto a = CSVLoader::load(argv[1]);
    auto b = CSVLoader::load(argv[2]);
    auto matches = CrossMatch::match(a, b, radius);
    std::cout << "---------------------------------------\n";
    std::cout << "| Crossmatch Catalogs |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Finds pairs of stars from two catalogs that are within the specified radius.\n";
    std::cout << "| Each line shows: indices of matching stars in catalog 1 and catalog 2.\n";
    std::cout << "| Example: 0,0 means star 0 in catalog 1 matches star 0 in catalog 2.\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Total matches found: " << matches.size() << " |" << std::endl;
    std::cout << "---------------------------------------\n";
    for (auto &p : matches)
    {
        std::cout << p.first << "," << p.second << "\n";
    }
    std::cout << "---------------------------------------\n";
    return 0;
}
