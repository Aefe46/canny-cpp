// Compares this detector with OpenCV on one image. Usage: bench <image>
// OpenCV is limited to one thread because this detector uses one.

#include <algorithm>
#include <chrono>
#include <exception>
#include <iostream>
#include <vector>

#include <opencv2/imgcodecs.hpp>

#include "canny/canny.hpp"
#include "opencv_bridge.hpp"

namespace {

constexpr int runs = 50;

template <typename Work>
double median_ms(Work work) {
    std::vector<double> times;
    for (int i = 0; i < runs; ++i) {
        const auto start = std::chrono::steady_clock::now();
        work();
        const std::chrono::duration<double, std::milli> elapsed =
            std::chrono::steady_clock::now() - start;
        times.push_back(elapsed.count());
    }
    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}

void report(const char* name, double ms) {
    std::cout << name << ": " << ms << " ms, " << 1000.0 / ms << " FPS\n";
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: bench <image>\n";
        return 1;
    }
    try {
        const cv::Mat gray = cv::imread(argv[1], cv::IMREAD_GRAYSCALE);
        if (gray.empty()) {
            std::cerr << "cannot read " << argv[1] << '\n';
            return 1;
        }
        std::cout << gray.cols << "x" << gray.rows << ", median of " << runs << " runs\n";

        cv::Mat ours;
        report("canny-cpp", median_ms([&] {
                   ours = to_mat(canny::detect_edges(from_gray(gray), 1.4f, 40.0f, 100.0f));
               }));

        cv::setNumThreads(1);
        cv::Mat blurred;
        cv::Mat reference;
        report("OpenCV   ", median_ms([&] {
                   cv::GaussianBlur(gray, blurred, cv::Size(11, 11), 1.4);
                   cv::Canny(blurred, reference, 40.0, 100.0, 3, true);
               }));

        cv::imwrite("edges_ours.png", ours);
        cv::imwrite("edges_opencv.png", reference);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
