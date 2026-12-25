// Shows a camera or video next to its edges. Usage: live [camera index | video file]

#include <chrono>
#include <exception>
#include <iostream>
#include <string>

#include <opencv2/highgui.hpp>
#include <opencv2/videoio.hpp>

#include "canny/canny.hpp"
#include "opencv_bridge.hpp"

int main(int argc, char** argv) {
    try {
        const std::string source = argc > 1 ? argv[1] : "0";
        const bool is_camera = source.find_first_not_of("0123456789") == std::string::npos;

        cv::VideoCapture capture;
        if (is_camera) {
            capture.open(std::stoi(source));
        } else {
            capture.open(source);
        }
        if (!capture.isOpened()) {
            std::cerr << "cannot open " << source << '\n';
            return 1;
        }

        cv::Mat frame;
        while (capture.read(frame)) {
            const cv::Mat gray = to_gray(frame);

            const auto start = std::chrono::steady_clock::now();
            const cv::Mat edges =
                to_mat(canny::detect_edges(from_gray(gray), 1.4f, 40.0f, 100.0f));
            const std::chrono::duration<double, std::milli> elapsed =
                std::chrono::steady_clock::now() - start;

            cv::Mat view;
            cv::hconcat(gray, edges, view);
            cv::putText(view, std::to_string(static_cast<int>(1000.0 / elapsed.count())) + " FPS",
                        {10, 30}, cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(255), 2);
            cv::imshow("canny-cpp (Esc to quit)", view);
            if (cv::waitKey(1) == 27) {
                break;
            }
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
