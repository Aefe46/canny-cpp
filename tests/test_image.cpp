#include "canny/image.hpp"
#include "check.hpp"

int main() {
    return run_tests([] {
        canny::Image<float> image(2, 3, 7.0f);
        CHECK(image.rows() == 2);
        CHECK(image.cols() == 3);
        CHECK(image(1, 2) == 7.0f);

        image(1, 0) = 4.0f;
        CHECK(image.row_ptr(1)[0] == 4.0f);
        CHECK(image(0, 0) == 7.0f);
        CHECK_THROWS(canny::Image<float>(0, 3), std::invalid_argument);

        CHECK(canny::reflect101(-1, 5) == 1);
        CHECK(canny::reflect101(-2, 5) == 2);
        CHECK(canny::reflect101(5, 5) == 3);
        CHECK(canny::reflect101(3, 5) == 3);
        CHECK(canny::reflect101(-4, 2) == 0);
        CHECK(canny::reflect101(9, 1) == 0);
    });
}
