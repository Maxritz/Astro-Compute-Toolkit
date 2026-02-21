#pragma once
#include <vector>

namespace astro
{

    class ONNXInference
    {
    public:
        static std::vector<double> infer(const std::vector<double> &input);
    };

}