#pragma once

#include <algorithm>
#include <cstdint>
#include <stdexcept>

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

#include "canny/image.hpp"

inline cv::Mat to_gray(const cv::Mat& frame) {
    if (frame.type() == CV_8UC1) {
        return frame;
    }
    if (frame.type() != CV_8UC3) {
        throw std::runtime_error("expected an 8-bit gray or BGR image");
    }
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    return gray;
}

inline canny::Image<float> from_gray(const cv::Mat& gray) {
    canny::Image<float> image(gray.rows, gray.cols);
    for (int row = 0; row < gray.rows; ++row) {
        const std::uint8_t* source = gray.ptr<std::uint8_t>(row);
        std::transform(source, source + gray.cols, image.row_ptr(row),
                       [](std::uint8_t value) { return static_cast<float>(value); });
    }
    return image;
}

inline cv::Mat to_mat(const canny::Image<std::uint8_t>& image) {
    cv::Mat mat(image.rows(), image.cols(), CV_8UC1);
    for (int row = 0; row < image.rows(); ++row) {
        std::copy_n(image.row_ptr(row), image.cols(), mat.ptr<std::uint8_t>(row));
    }
    return mat;
}
