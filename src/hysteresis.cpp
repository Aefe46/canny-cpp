#include "canny/canny.hpp"

#include <stdexcept>

namespace canny {

Image<std::uint8_t> hysteresis_threshold(const Image<float>& thin, float low, float high) {
    if (!(low >= 0.0f && low <= high)) {
        throw std::invalid_argument("thresholds must satisfy 0 <= low <= high");
    }

    struct Pixel {
        int row;
        int col;
    };

    const int rows = thin.rows();
    const int cols = thin.cols();
    Image<std::uint8_t> edges(rows, cols);

    // Pixels already accepted as edges whose neighbours are still unchecked.
    std::vector<Pixel> pending;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (thin(row, col) > 0.0f && thin(row, col) >= high) {
                edges(row, col) = 255;
                pending.push_back({row, col});
            }
        }
    }

    // An explicit stack instead of recursion: a long edge cannot overflow it.
    while (!pending.empty()) {
        const Pixel pixel = pending.back();
        pending.pop_back();

        for (int row = pixel.row - 1; row <= pixel.row + 1; ++row) {
            for (int col = pixel.col - 1; col <= pixel.col + 1; ++col) {
                if (row < 0 || row >= rows || col < 0 || col >= cols) {
                    continue;
                }
                const float value = thin(row, col);
                if (edges(row, col) == 0 && value > 0.0f && value >= low) {
                    edges(row, col) = 255;
                    pending.push_back({row, col});
                }
            }
        }
    }
    return edges;
}

}  // namespace canny
