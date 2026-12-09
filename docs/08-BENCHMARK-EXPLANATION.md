# Benchmark Explanation

The benchmark is in `backend/src/benchmark.cpp`. It uses `#include <chrono>`, `std::chrono::steady_clock`, `std::chrono::duration_cast`, and **nanoseconds**. It does not use `high_resolution_clock`, microseconds, or milliseconds.

## What is measured

`averageSearchTime` starts a `steady_clock` timestamp, runs one chosen Binary Search implementation repeatedly, records a second timestamp, then calculates:

```text
elapsed nanoseconds / (trials × targets per trial)
```

The result is average nanoseconds per search. A `volatile int checksum` receives every returned index so the search result is used during the timed loop.

## Repetitions and targets

For each available requested size (`100`, `500`, `1000`, `2000`, `3000`, `4000`), the backend chooses three actual IDs from the sorted portion:

1. First ID.
2. Middle ID.
3. Last ID.

It runs each target 1,000 times for the iterative implementation and 1,000 times for the recursive implementation. The target sequence and input size are the same for both. Before timing, it verifies that the two functions return equal indexes for all three targets. A requested size larger than the loaded user count is skipped.

## What is excluded

Dataset file reading, duplicate checking during loading, degree counting, and Insertion Sort happen before `runBenchmark` is called. They are not inside the timed loop. API request and JSON serialization time are also outside the backend measurements.

## Interpretation

Time complexity describes how operations grow as input size increases. The measured nanoseconds are observations on one machine and can vary due to CPU scheduling, compiler optimization, function-call overhead, and timer noise. A lower observed value does not change the O(log n) complexity of either algorithm.

## API and chart path

`GET /api/benchmark` returns `unit: "nanoseconds"` plus actual `inputSize`, `iterativeAverageNanoseconds`, and `recursiveAverageNanoseconds` values. `PerformanceAnalysis` receives this response and sends the results to `BenchmarkChart`, an SVG renderer. It does not convert units to milliseconds.

The project does not store benchmark history, accept benchmark parameters, or provide a trial-count field in its API response.
