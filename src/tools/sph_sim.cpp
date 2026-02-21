#include <iostream>
#include <vector>
#include "../../include/io/csv_loader.h"
#include "../../include/hydro/sph.h"

int main(int argc, char **argv)
{
    using namespace astro;
    if (argc < 2)
    {
        std::cerr << "Usage: sph_sim <stars.csv>" << std::endl;
        return 1;
    }
    auto stars = CSVLoader::load(argv[1]);
    if (stars.empty())
    {
        std::cerr << "no points" << std::endl;
        return 1;
    }
    std::vector<Vec3> pts;
    for (auto &s : stars)
        pts.push_back(s.pos);
    auto dens = SPH::compute_density(pts, std::vector<double>(pts.size(), 1.0), 1.0);
    double rho = dens.empty() ? 0.0 : dens[0];
    std::cout << "---------------------------------------\n";
    std::cout << "| SPH Simulation |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Computes density at each particle using Smoothed Particle Hydrodynamics.\n";
    std::cout << "| Output: density at the first particle.\n";
    std::cout << "---------------------------------------\n";
    std::cout << "density at first particle = " << rho << std::endl;
    std::cout << "---------------------------------------\n";
    return 0;
}