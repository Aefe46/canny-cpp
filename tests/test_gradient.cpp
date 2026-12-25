#include "canny/canny.hpp"
#include "check.hpp"

int main() {
    return run_tests([] {
        // Brightness grows by 10 per column (or per row); Sobel scales it by 8.
        canny::Image<float> to_right(5, 6);
        canny::Image<float> downwards(5, 6);
        canny::Image<float> both(5, 6);
        for (int row = 0; row < 5; ++row) {
            for (int col = 0; col < 6; ++col) {
                to_right(row, col) = 10.0f * static_cast<float>(col);
                downwards(row, col) = 10.0f * static_cast<float>(row);
                both(row, col) = 3.0f * static_cast<float>(col) + 4.0f * static_cast<float>(row);
            }
        }

        const canny::Gradient horizontal = canny::compute_gradient(to_right);
        CHECK(horizontal.magnitude.rows() == 5);
        CHECK(horizontal.magnitude.cols() == 6);
        CHECK_NEAR(horizontal.gx(2, 3), 80.0, 1e-3);
        CHECK_NEAR(horizontal.gy(2, 3), 0.0, 1e-3);
        CHECK_NEAR(horizontal.gx(0, 3), 80.0, 1e-3);
        CHECK_NEAR(horizontal.gx(2, 0), 0.0, 1e-3);  // mirrored border

        const canny::Gradient vertical = canny::compute_gradient(downwards);
        CHECK_NEAR(vertical.gx(2, 3), 0.0, 1e-3);
        CHECK_NEAR(vertical.gy(2, 3), 80.0, 1e-3);

        const canny::Gradient slanted = canny::compute_gradient(both);
        CHECK_NEAR(slanted.gx(2, 3), 24.0, 1e-3);
        CHECK_NEAR(slanted.gy(2, 3), 32.0, 1e-3);
        CHECK_NEAR(slanted.magnitude(2, 3), 40.0, 1e-3);
    });
}
