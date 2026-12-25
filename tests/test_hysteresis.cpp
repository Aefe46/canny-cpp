#include "canny/canny.hpp"
#include "check.hpp"

int main() {
    return run_tests([] {
        canny::Image<float> thin(5, 7);
        thin(0, 0) = 100.0f;  // strong, exactly at the high threshold
        thin(1, 1) = 50.0f;   // weak, touches the strong pixel diagonally
        thin(1, 2) = 40.0f;   // weak, exactly at the low threshold, reached via (1, 1)
        thin(1, 3) = 39.0f;   // below low, breaks the chain
        thin(1, 4) = 50.0f;   // weak, not connected to a strong pixel
        thin(4, 6) = 60.0f;   // weak and alone in the corner

        const canny::Image<std::uint8_t> edges = canny::hysteresis_threshold(thin, 40.0f, 100.0f);
        CHECK(edges(0, 0) == 255);
        CHECK(edges(1, 1) == 255);
        CHECK(edges(1, 2) == 255);
        CHECK(edges(1, 3) == 0);
        CHECK(edges(1, 4) == 0);
        CHECK(edges(4, 6) == 0);
        CHECK(edges(3, 3) == 0);

        // Zero is background even when low is zero.
        CHECK(canny::hysteresis_threshold(thin, 0.0f, 100.0f)(0, 1) == 0);
        CHECK(canny::hysteresis_threshold(thin, 0.0f, 0.0f)(3, 3) == 0);

        CHECK_THROWS(canny::hysteresis_threshold(thin, 100.0f, 40.0f), std::invalid_argument);
        CHECK_THROWS(canny::hysteresis_threshold(thin, -1.0f, 40.0f), std::invalid_argument);
    });
}
