#include "canny/canny.hpp"

namespace canny {

Image<std::uint8_t> detect_edges(const Image<float>& image, float sigma, float low, float high) {
    const Image<float> smoothed = gaussian_smooth(image, sigma);
    const Gradient gradient = compute_gradient(smoothed);
    const Image<float> thin = non_maximum_suppression(gradient);
    return hysteresis_threshold(thin, low, high);
}

}  // namespace canny
