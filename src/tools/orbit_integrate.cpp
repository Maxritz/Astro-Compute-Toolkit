#include <iostream>
#include <vector>
#include "../../include/io/csv_loader.h"
#include "../../include/gravity/orbit_integration.h"

int main(int argc, char **argv)
{
    using namespace astro;
    if (argc < 3)
    {
        std::cerr << "Usage: orbit_integrate <stars.csv> <dt>" << std::endl;
        return 1;
    }
    auto stars = CSVLoader::load(argv[1]);
    if (stars.size() < 2)
    {
        std::cerr << "Need at least two bodies" << std::endl;
        return 1;
    }
    double dt = std::stod(argv[2]);
    std::vector<Vec3> pos, vel;
    std::vector<double> mass;
    for (auto &s : stars)
    {
        pos.push_back(s.pos);
        vel.emplace_back(0, 0, 0);
        mass.push_back(1.0);
    }
    OrbitIntegrator::rk4_step(pos, vel, mass, dt);
    std::cout << "---------------------------------------\n";
    std::cout << "| Orbit Integrate |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Integrates the orbits of stars for a single time step.\n";
    std::cout << "| Each line shows: star index and new position (x,y,z) after integration.\n";
    std::cout << "---------------------------------------\n";
    for (size_t i = 0; i < pos.size(); ++i)
        std::cout << i << ": " << pos[i].x << "," << pos[i].y << "," << pos[i].z << std::endl;
    std::cout << "---------------------------------------\n";
    return 0;
}