#include <iostream>
#include <string>
#include "../../include/io/csv_loader.h"
#include "../../include/spatial/knn.h"

using namespace astro;

int main(int argc, char **argv)
{
    if (argc < 5)
    {
        std::cout << "Usage: stellar_neighborhood <stars.csv> <x> <y> <z> <k>" << std::endl;
        return 1;
    }
    std::string path = argv[1];
    double x = std::stod(argv[2]);
    double y = std::stod(argv[3]);
    double z = std::stod(argv[4]);
    int k = 1;
    if (argc >= 6)
        k = std::stoi(argv[5]);
    auto stars = CSVLoader::load(path);
    std::cout << "---------------------------------------\n";
    std::cout << "| Stellar Neighborhood |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Finds the k nearest stars to the given 3D coordinates.\n";
    std::cout << "| Each line shows: star ID and its distance from the query point.\n";
    std::cout << "| Example: Sol,5e-06 means Sol is 5e-06 units from the query.\n";
    std::cout << "---------------------------------------\n";
    Vec3 q{x, y, z};
    auto res = KNN::search(stars, q, k);
    for (auto &r : res)
    {
        std::string id = stars[r.index].id;
        if (id.empty()) id = std::to_string(r.index);
        std::cout << id << "," << sqrt(r.dist2) << "\n";
    }
    return 0;
}
