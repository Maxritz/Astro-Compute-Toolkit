#include "../../include/visualization/plot_2d.h"
#include <iostream>

namespace astro
{

    void Plot2D::scatter(const std::vector<double> &x, const std::vector<double> &y)
    {
        std::cout << "Plotting 2D scatter (" << x.size() << " points)" << std::endl;
    }

}