#include <cassert>
#include "../../include/domains/cosmology.h"

int main()
{
    using namespace astro;
    double h = Cosmology::hubble_parameter(1.0);
    assert(h > 0);
    return 0;
}