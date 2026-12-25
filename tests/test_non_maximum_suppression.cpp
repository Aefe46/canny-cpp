#include "canny/canny.hpp"
#include "check.hpp"

namespace {

// Same gradient direction everywhere, magnitude filled in by each test.
canny::Gradient make_gradient(int rows, int cols, float gx, float gy) {
    return {canny::Image<float>(rows, cols, gx), canny::Image<float>(rows, cols, gy),
            canny::Image<float>(rows, cols)};
}

}  // namespace

int main() {
    return run_tests([] {
        // A vertical ridge is thinned to its highest column.
        canny::Gradient ridge = make_gradient(5, 5, 1.0f, 0.0f);
        for (int row = 0; row < 5; ++row) {
            ridge.magnitude(row, 1) = 5.0f;
            ridge.magnitude(row, 2) = 10.0f;
            ridge.magnitude(row, 3) = 5.0f;
        }
        const canny::Image<float> thin = canny::non_maximum_suppression(ridge);
        CHECK(thin(2, 1) == 0.0f);
        CHECK(thin(2, 2) == 10.0f);
        CHECK(thin(2, 3) == 0.0f);
        CHECK(thin(0, 2) == 0.0f);  // image border
        CHECK(thin(4, 2) == 0.0f);

        // Two equal columns leave exactly one: the right one.
        canny::Gradient plateau = make_gradient(3, 4, 1.0f, 0.0f);
        plateau.magnitude(1, 1) = 10.0f;
        plateau.magnitude(1, 2) = 10.0f;
        const canny::Image<float> single = canny::non_maximum_suppression(plateau);
        CHECK(single(1, 1) == 0.0f);
        CHECK(single(1, 2) == 10.0f);

        // The centre beats only the two neighbours on one line, so it survives
        // only when the gradient points along that line.
        const float directions[4][2] = {{1, 0}, {1, 1}, {0, 1}, {1, -1}};
        const int offsets[4][2] = {{0, 1}, {1, 1}, {1, 0}, {-1, 1}};
        for (int weak_line = 0; weak_line < 4; ++weak_line) {
            for (int direction = 0; direction < 4; ++direction) {
                for (float sign : {1.0f, -1.0f}) {
                    canny::Gradient g = make_gradient(3, 3, sign * directions[direction][0],
                                                      sign * directions[direction][1]);
                    for (int row = 0; row < 3; ++row) {
                        for (int col = 0; col < 3; ++col) g.magnitude(row, col) = 20.0f;
                    }
                    g.magnitude(1, 1) = 10.0f;
                    const int dr = offsets[weak_line][0];
                    const int dc = offsets[weak_line][1];
                    g.magnitude(1 + dr, 1 + dc) = 5.0f;
                    g.magnitude(1 - dr, 1 - dc) = 5.0f;

                    const float expected = direction == weak_line ? 10.0f : 0.0f;
                    CHECK(canny::non_maximum_suppression(g)(1, 1) == expected);
                }
            }
        }
    });
}
