#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace canny {

// A single-channel image. Pixels are stored row by row in one block.
template <typename T>
class Image {
public:
    Image() = default;

    Image(int rows, int cols, T value = T{}) : rows_(rows), cols_(cols) {
        if (rows <= 0 || cols <= 0) {
            throw std::invalid_argument("image size must be positive");
        }
        pixels_.assign(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols), value);
    }

    int rows() const { return rows_; }
    int cols() const { return cols_; }

    // Not bounds-checked: this runs for every pixel.
    T& operator()(int row, int col) { return pixels_[index(row, col)]; }
    const T& operator()(int row, int col) const { return pixels_[index(row, col)]; }

    T* row_ptr(int row) { return pixels_.data() + index(row, 0); }
    const T* row_ptr(int row) const { return pixels_.data() + index(row, 0); }

private:
    std::size_t index(int row, int col) const {
        return static_cast<std::size_t>(row) * static_cast<std::size_t>(cols_) +
               static_cast<std::size_t>(col);
    }

    int rows_ = 0;
    int cols_ = 0;
    std::vector<T> pixels_;
};

// Maps an out-of-range index back inside [0, size) by mirroring around the
// border pixel: -1 -> 1, -2 -> 2, size -> size - 2.
inline int reflect101(int i, int size) {
    if (size == 1) {
        return 0;
    }
    while (i < 0 || i >= size) {
        i = i < 0 ? -i : 2 * (size - 1) - i;
    }
    return i;
}

}  // namespace canny
