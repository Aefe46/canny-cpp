#include "canny/canny.hpp"

#include <cmath>

namespace canny {

Gradient compute_gradient(const Image<float>& smoothed) {
    const int rows = smoothed.rows();
    const int cols = smoothed.cols();
    Gradient gradient{Image<float>(rows, cols), Image<float>(rows, cols),
                      Image<float>(rows, cols)};

    for (int row = 0; row < rows; ++row) {
        const float* above = smoothed.row_ptr(reflect101(row - 1, rows));
        const float* here = smoothed.row_ptr(row);
        const float* below = smoothed.row_ptr(reflect101(row + 1, rows));

        for (int col = 0; col < cols; ++col) {
            const int left = reflect101(col - 1, cols);
            const int right = reflect101(col + 1, cols);

            // Right column minus left column, and bottom row minus top row.
            const float gx = (above[right] + 2.0f * here[right] + below[right]) -
                             (above[left] + 2.0f * here[left] + below[left]);
            const float gy = (below[left] + 2.0f * below[col] + below[right]) -
                             (above[left] + 2.0f * above[col] + above[right]);

            gradient.gx(row, col) = gx;
            gradient.gy(row, col) = gy;
            gradient.magnitude(row, col) = std::sqrt(gx * gx + gy * gy);
        }
    }
    return gradient;
}

}  // namespace canny
