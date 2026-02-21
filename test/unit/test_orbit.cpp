#include <cassert>
#include "../../include/gr/gw_waveforms.h"

int main()
{
    using namespace astro;
    auto h = GWWaveforms::chirp(0, 1, 1, 1, 0.001);
    assert(!h.empty());
    return 0;
}