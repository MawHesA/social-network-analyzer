#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "dataset.h"

const int BENCHMARK_SIZE_COUNT = 6;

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

SearchResult searchUser(const Dataset& dataset, int userId);
BenchmarkResults runBenchmark(const Dataset& dataset);

#endif
