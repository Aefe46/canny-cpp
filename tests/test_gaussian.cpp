#include "canny/canny.hpp"
#include "check.hpp"

int main() {
    return run_tests([] {
        const std::vector<float> kernel = canny::gaussian_kernel(1.0f);
        CHECK(kernel.size() == 7);
        if (kernel.size() != 7) return;

        float sum = 0.0f;
        for (float weight : kernel) sum += weight;
        CHECK_NEAR(sum, 1.0, 1e-5);
        CHECK_NEAR(kernel[0], kernel[6], 1e-7);
        CHECK_NEAR(kernel[4] / kernel[3], std::exp(-0.5), 1e-5);
        CHECK(canny::gaussian_kernel(1.4f).size() == 11);
        CHECK_THROWS(canny::gaussian_kernel(0.0f), std::invalid_argument);

        // A flat image stays flat, borders included.
        const canny::Image<float> flat =
            canny::gaussian_smooth(canny::Image<float>(9, 12, 100.0f), 1.0f);
        CHECK(flat.rows() == 9);
        CHECK(flat.cols() == 12);
        CHECK_NEAR(flat(0, 0), 100.0, 1e-3);
        CHECK_NEAR(flat(8, 11), 100.0, 1e-3);
        CHECK_NEAR(flat(4, 6), 100.0, 1e-3);

        // One bright pixel spreads into the 2D kernel.
        canny::Image<float> point(15, 17);
        point(7, 8) = 1.0f;
        const canny::Image<float> blurred = canny::gaussian_smooth(point, 1.0f);
        CHECK_NEAR(blurred(7, 8), kernel[3] * kernel[3], 1e-6);
        CHECK_NEAR(blurred(8, 10), kernel[4] * kernel[5], 1e-6);
        CHECK_NEAR(blurred(7, 12), 0.0, 1e-6);

        // Column -1 mirrors column 1, so column 0 sees this line twice.
        canny::Image<float> line(9, 9);
        for (int row = 0; row < 9; ++row) line(row, 1) = 1.0f;
        CHECK_NEAR(canny::gaussian_smooth(line, 1.0f)(4, 0), 2.0 * kernel[4], 1e-5);
    });
}
