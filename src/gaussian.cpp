#include "canny/canny.hpp"

#include <cmath>
#include <stdexcept>

namespace canny {

std::vector<float> gaussian_kernel(float sigma) {
    if (!(sigma > 0.0f)) {
        throw std::invalid_argument("sigma must be positive");
    }

    const int radius = static_cast<int>(std::ceil(3.0f * sigma));
    std::vector<float> kernel;
    float sum = 0.0f;
    for (int x = -radius; x <= radius; ++x) {
        const float weight = std::exp(-static_cast<float>(x * x) / (2.0f * sigma * sigma));
        kernel.push_back(weight);
        sum += weight;
    }

    // Weights that add up to 1 keep the overall brightness unchanged.
    for (float& weight : kernel) {
        weight /= sum;
    }
    return kernel;
}

// A 2D Gaussian is the product of two 1D Gaussians, so blurring the rows and
// then the columns gives the same result with far fewer multiplications.
Image<float> gaussian_smooth(const Image<float>& image, float sigma) {
    const std::vector<float> kernel = gaussian_kernel(sigma);
    const int radius = static_cast<int>(kernel.size() / 2);
    const float* weights = kernel.data() + radius;  // weights[0] is the centre
    const int rows = image.rows();
    const int cols = image.cols();

    Image<float> horizontal(rows, cols);
    for (int row = 0; row < rows; ++row) {
        const float* in = image.row_ptr(row);
        float* out = horizontal.row_ptr(row);
        for (int col = 0; col < cols; ++col) {
            const bool inside = col >= radius && col < cols - radius;
            float sum = 0.0f;
            for (int k = -radius; k <= radius; ++k) {
                sum += weights[k] * in[inside ? col + k : reflect101(col + k, cols)];
            }
            out[col] = sum;
        }
    }

    // Adding whole rows at a time reads memory in order, which is much faster
    // than walking down each column.
    Image<float> result(rows, cols);
    for (int row = 0; row < rows; ++row) {
        float* out = result.row_ptr(row);
        for (int k = -radius; k <= radius; ++k) {
            const float* in = horizontal.row_ptr(reflect101(row + k, rows));
            for (int col = 0; col < cols; ++col) {
                out[col] += weights[k] * in[col];
            }
        }
    }
    return result;
}

}  // namespace canny
