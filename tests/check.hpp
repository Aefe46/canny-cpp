#pragma once

#include <cmath>
#include <exception>
#include <iostream>

inline int failures = 0;

#define CHECK(condition)                                                          \
    do {                                                                          \
        if (!(condition)) {                                                       \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " << #condition << '\n'; \
            ++failures;                                                           \
        }                                                                         \
    } while (false)

#define CHECK_NEAR(actual, expected, tolerance)                                       \
    do {                                                                              \
        const double a_ = (actual);                                                   \
        const double e_ = (expected);                                                 \
        if (!(std::abs(a_ - e_) <= (tolerance))) {                                    \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " << #actual << " is " << a_ \
                      << ", expected " << e_ << '\n';                                 \
            ++failures;                                                               \
        }                                                                             \
    } while (false)

#define CHECK_THROWS(expression, exception_type)                                   \
    do {                                                                           \
        bool thrown_ = false;                                                      \
        try {                                                                      \
            (void)(expression);                                                    \
        } catch (const exception_type&) {                                          \
            thrown_ = true;                                                        \
        }                                                                          \
        if (!thrown_) {                                                            \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " << #expression        \
                      << " did not throw " << #exception_type << '\n';             \
            ++failures;                                                            \
        }                                                                          \
    } while (false)

// Runs the test body and turns failures into the process exit code.
template <typename Body>
int run_tests(Body body) {
    try {
        body();
    } catch (const std::exception& error) {
        std::cerr << "stopped by exception: " << error.what() << '\n';
        return 1;
    }
    return failures == 0 ? 0 : 1;
}
