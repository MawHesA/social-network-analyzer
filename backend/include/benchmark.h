#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "dataset.h"

const int BENCHMARK_SIZE_COUNT = 6;
const int MAX_CONFIGURED_BENCHMARK_SIZES = 100;

struct SearchResult {
    int userId;
    bool found;
    int friendCount;
    int iterativeIndex;
    int recursiveIndex;
    long long iterativeNanoseconds;
    long long recursiveNanoseconds;
    bool algorithmsAgree;
};

struct BenchmarkItem {
    int inputSize;
    long long iterativeAverageNanoseconds;
    long long recursiveAverageNanoseconds;
};

struct BenchmarkResults {
    BenchmarkItem items[BENCHMARK_SIZE_COUNT];
    int count;
    bool valid;
};

struct ConfiguredBenchmarkItem {
    int inputSize;
    int target;
    bool found;
    int iterativeIndex;
    int recursiveIndex;
    long long iterativeAverageNanoseconds;
    long long recursiveAverageNanoseconds;
};

struct ConfiguredBenchmarkResults {
    ConfiguredBenchmarkItem items[MAX_CONFIGURED_BENCHMARK_SIZES];
    int count;
    int repetitions;
    bool valid;
};

SearchResult searchUser(const Dataset& dataset, int userId);
BenchmarkResults runBenchmark(const Dataset& dataset);
ConfiguredBenchmarkResults runConfiguredBenchmark(const Dataset& dataset,
    const int inputSizes[], int inputSizeCount, int target, int repetitions);

#endif
