#include "canny/canny.hpp"
#include "check.hpp"

int main() {
    return run_tests([] {
        const canny::Image<std::uint8_t> nothing =
            canny::detect_edges(canny::Image<float>(20, 20, 80.0f), 1.0f, 20.0f, 60.0f);
        for (int row = 0; row < 20; ++row) {
            for (int col = 0; col < 20; ++col) CHECK(nothing(row, col) == 0);
        }

        // Dark left half, bright right half: one thin line at the step.
        canny::Image<float> step(20, 20);
        for (int row = 0; row < 20; ++row) {
            for (int col = 10; col < 20; ++col) step(row, col) = 200.0f;
        }
        const canny::Image<std::uint8_t> edges = canny::detect_edges(step, 1.0f, 50.0f, 150.0f);
        for (int row = 1; row < 19; ++row) {
            int count = 0;
            for (int col = 0; col < 20; ++col) {
                if (edges(row, col) == 255) {
                    ++count;
                    CHECK(col == 9 || col == 10);
                }
            }
            CHECK(count == 1);
        }
    });
}
