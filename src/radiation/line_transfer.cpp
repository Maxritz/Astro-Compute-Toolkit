#include "../../include/radiation/line_transfer.h"

namespace astro
{

    double LineTransfer::optical_depth(double kappa, double density, double L)
    {
        return kappa * density * L;
    }

} // namespace astro
