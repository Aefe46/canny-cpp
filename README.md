# canny-cpp

Canny edge detection written from scratch in C++17. The detector has no
dependencies; OpenCV is used only to read frames and as the baseline.

![Input images next to the edges this detector finds](docs/demo.gif)

The edges in the GIF are thickened slightly so they survive downscaling.

## Build and test

```
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

If OpenCV is installed, this also builds two programs:

- `live [camera index | video file]` shows the input next to its edges
- `bench <image>` times the detector against OpenCV

## How it works

1. Gaussian blur
2. Sobel gradient
3. Non-maximum suppression in four directions
4. Hysteresis thresholding

Each step has its own file in `src/` and its own test in `tests/`.

## Results

On the 512x512 `cameraman.png` from the
[Python version](https://github.com/Aefe46/inf605-canny-edge-detector)
(sigma 1.4, thresholds 40 and 100), this detector marks the same 7285 edge
pixels as the Python version, with no pixel different.

| Version | Time | FPS |
|---|---|---|
| Python version (NumPy) | 132 ms | 7.6 |
| canny-cpp | 7.0 ms | 143 |
| OpenCV `GaussianBlur` + `Canny` | 0.94 ms | 1070 |

How these were measured:

- i7-12650H, CachyOS Linux, power profile `performance`, every program pinned
  to one core with `taskset -c 2`
- GCC 16.2 with `-O3`, OpenCV 5.1 limited to one thread, Python 3.14 with
  NumPy 2.5
- C++ times are the median of 50 runs (`bench`); five repeats gave 6.95 to
  7.02 ms
- Python times are the median of 5 runs (`tools/bench_python.py`); three
  repeats gave 131 to 143 ms

OpenCV is faster mainly because it uses SIMD instructions and integer
arithmetic. Its edges differ from these in 348 pixels.
