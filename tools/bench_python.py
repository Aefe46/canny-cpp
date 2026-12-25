"""Time the Python version on one image, with the same settings as apps/bench.cpp.

Usage: python tools/bench_python.py <path to inf605-canny-edge-detector> <image>
"""

import statistics
import sys
import time

if len(sys.argv) != 3:
    sys.exit(__doc__)

sys.path.insert(0, sys.argv[1])

from src.canny import canny
from src.gaussian import load_image

RUNS = 5

image = load_image(sys.argv[2])
times = []
for _ in range(RUNS):
    start = time.perf_counter()
    canny(image, 1.4, 40, 100)
    times.append((time.perf_counter() - start) * 1000)

ms = statistics.median(times)
print(f"{image.shape[1]}x{image.shape[0]}, median of {RUNS} runs")
print(f"Python: {ms:.1f} ms, {1000 / ms:.2f} FPS")
