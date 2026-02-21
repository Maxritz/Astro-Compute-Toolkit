#include <iostream>
#include <vector>
#include "../../include/io/csv_loader.h"
#include "../../include/gravity/nbody_direct.h"

int main(int argc, char **argv)
{
    using namespace astro;
    if (argc < 2)
    {
        std::cerr << "Usage: nbody_sim <stars.csv>" << std::endl;
        return 1;
    }
    auto stars = CSVLoader::load(argv[1]);
    size_t n = stars.size();
    if (n == 0)
    {
        std::cerr << "No bodies loaded" << std::endl;
        return 1;
    }
    std::vector<Vec3> pos(n), acc;
    std::vector<double> mass(n, 1.0);
    for (size_t i = 0; i < n; ++i)
        pos[i] = stars[i].pos;
    NBodyDirect::compute_accelerations(pos, mass, acc);
    std::cout << "---------------------------------------\n";
    std::cout << "| N-body Simulation |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Computes gravitational accelerations for all stars.\n";
    std::cout << "| Each line shows: star index and acceleration vector (x,y,z).\n";
    std::cout << "---------------------------------------\n";
    for (size_t i = 0; i < acc.size(); ++i)
        std::cout << i << "," << acc[i].x << "," << acc[i].y << "," << acc[i].z << std::endl;
    std::cout << "---------------------------------------\n";
    return 0;
}