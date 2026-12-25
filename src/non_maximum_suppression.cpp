#include "canny/canny.hpp"

#include <cmath>

namespace canny {

Image<float> non_maximum_suppression(const Gradient& gradient) {
    // Comparing |gy| with |gx| * tan(angle) picks the direction without
    // calling atan2 for every pixel.
    constexpr float tan_22_5 = 0.41421356f;
    constexpr float tan_67_5 = 2.41421356f;

    const Image<float>& magnitude = gradient.magnitude;
    Image<float> thin(magnitude.rows(), magnitude.cols());

    for (int row = 1; row < magnitude.rows() - 1; ++row) {
        for (int col = 1; col < magnitude.cols() - 1; ++col) {
            const float gx = gradient.gx(row, col);
            const float gy = gradient.gy(row, col);
            const float abs_gx = std::abs(gx);
            const float abs_gy = std::abs(gy);

            // Step to the left or upper neighbour; the other one is opposite.
            int dr = -1;
            int dc = 0;
            if (abs_gy < tan_22_5 * abs_gx) {
                dr = 0;
                dc = -1;
            } else if (abs_gy < tan_67_5 * abs_gx) {
                // y grows downwards, so equal signs point to the lower right.
                dc = (gx > 0.0f) == (gy > 0.0f) ? -1 : 1;
            }

            const float current = magnitude(row, col);
            // >= on one side and > on the other keeps one of two equal pixels.
            if (current >= magnitude(row + dr, col + dc) &&
                current > magnitude(row - dr, col - dc)) {
                thin(row, col) = current;
            }
        }
    }
    return thin;
}

}  // namespace canny
