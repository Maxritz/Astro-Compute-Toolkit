#include "../../include/visualization/plot_3d.h"
#include <iostream>

namespace astro
{

    void Plot3D::scatter(const std::vector<double> &x, const std::vector<double> &y, const std::vector<double> &z)
    {
        std::cout << "Plotting 3D scatter (" << x.size() << " points)" << std::endl;
    }

}