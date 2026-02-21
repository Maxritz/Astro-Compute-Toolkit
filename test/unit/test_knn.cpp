#include <cassert>
#include "../..//include/spatial/knn.h"
#include "../..//include/core/types.h"

int main()
{
    using namespace astro;
    std::vector<StarRecord> stars;
    for (int i = 0; i < 10; ++i)
    {
        StarRecord s;
        s.id = std::to_string(i);
        s.pos = {double(i), 0, 0};
        stars.push_back(s);
    }
    Vec3 q{4.4, 0, 0};
    auto res = KNN::search(stars, q, 1);
    assert(res.size() == 1);
    assert(res[0].index == 4 || res[0].index == 5);
    return 0;
}