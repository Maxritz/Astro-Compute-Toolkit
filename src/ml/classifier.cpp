#include "../../include/ml/classifier.h"
#include <cmath>
#include <queue>
#include <map>

namespace astro
{

    int Classifier::knn(const std::vector<std::vector<double>> &train,
                        const std::vector<int> &labels,
                        const std::vector<double> &point,
                        int k)
    {
        int n = train.size();
        using Pair = std::pair<double, int>;
        std::priority_queue<Pair> heap;
        for (int i = 0; i < n; ++i)
        {
            double d2 = 0;
            for (size_t j = 0; j < point.size(); ++j)
            {
                double diff = train[i][j] - point[j];
                d2 += diff * diff;
            }
            if ((int)heap.size() < k)
                heap.emplace(d2, labels[i]);
            else if (d2 < heap.top().first)
            {
                heap.pop();
                heap.emplace(d2, labels[i]);
            }
        }
        std::map<int, int> count;
        while (!heap.empty())
        {
            count[heap.top().second]++;
            heap.pop();
        }
        int best = -1, bestc = 0;
        for (auto &p : count)
            if (p.second > bestc)
            {
                bestc = p.second;
                best = p.first;
            }
        return best;
    }

}