#include "../../include/ml/onnx_inference.h"

namespace astro
{

    std::vector<double> ONNXInference::infer(const std::vector<double> &input)
    {
        // stub returns zeros same size
        return std::vector<double>(input.size(), 0.0);
    }

}