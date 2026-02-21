#include "../../include/imaging/image_subtraction.h"

namespace astro
{

    std::vector<std::vector<double>> ImageSubtraction::subtract(const std::vector<std::vector<double>> &a,
                                                                const std::vector<std::vector<double>> &b)
    {
        int n = a.size();
        int m = a[0].size();
        std::vector<std::vector<double>> out(n, std::vector<double>(m));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                out[i][j] = a[i][j] - b[i][j];
        return out;
    }

} // namespace astro
