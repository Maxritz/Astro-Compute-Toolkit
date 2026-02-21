#pragma once
#include <vector>

namespace astro
{

    class Classifier
    {
    public:
        // simple kNN classifier with provided training
        static int knn(const std::vector<std::vector<double>> &train,
                       const std::vector<int> &labels,
                       const std::vector<double> &point,
                       int k = 1);
    };

}