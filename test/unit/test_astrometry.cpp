#include <cassert>
#include "../../include/astrometry/coordinates.h"

int main()
{
    using namespace astro;
    Equatorial eq{0, 0};
    auto gal = Coordinates::equatorial_to_galactic(eq);
    assert(gal.l >= 0);
    return 0;
}