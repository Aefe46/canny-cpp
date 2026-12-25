#pragma once

#include <cstdint>
#include <vector>

#include "canny/image.hpp"

namespace canny {

struct Gradient {
    Image<float> gx;         // positive when brightness increases to the right
    Image<float> gy;         // positive when brightness increases downwards
    Image<float> magnitude;  // sqrt(gx^2 + gy^2)
};

// Normalised 1D Gaussian with radius ceil(3 * sigma).
// Throws std::invalid_argument if sigma <= 0.
std::vector<float> gaussian_kernel(float sigma);

// Gaussian blur with reflect-101 borders; the output has the input's size.
Image<float> gaussian_smooth(const Image<float>& image, float sigma);

// 3x3 Sobel derivatives (not normalised) with reflect-101 borders.
Gradient compute_gradient(const Image<float>& smoothed);

// Keeps a pixel's magnitude only if it is a local maximum along the gradient,
// using four directions. Pixel p with neighbours a (left or upper) and
// b (right or lower) survives when p >= a and p > b.
// The one-pixel image border is always 0.
Image<float> non_maximum_suppression(const Gradient& gradient);

// Returns 255 for pixels >= high, and for pixels >= low that are 8-connected to
// them through other such pixels; 0 elsewhere. Zero input is never an edge.
// Throws std::invalid_argument unless 0 <= low <= high.
Image<std::uint8_t> hysteresis_threshold(const Image<float>& thin, float low, float high);

// The four steps above in order.
Image<std::uint8_t> detect_edges(const Image<float>& image, float sigma, float low, float high);

}  // namespace canny
