#include "benchmark.h"
#include "binary_search.h"

#include <chrono>

SearchResult searchUser(const Dataset& dataset, int userId) {
    SearchResult result{};
    result.userId = userId;

    if (!dataset.loaded) {
        return result;
    }

    std::chrono::steady_clock::time_point iterativeStart = std::chrono::steady_clock::now();
    result.iterativeIndex = binarySearchIterative(
        const_cast<int*>(dataset.userIds), dataset.totalUsers, userId);
    std::chrono::steady_clock::time_point iterativeEnd = std::chrono::steady_clock::now();

    std::chrono::steady_clock::time_point recursiveStart = std::chrono::steady_clock::now();
    result.recursiveIndex = binarySearchRecursive(
        const_cast<int*>(dataset.userIds), 0, dataset.totalUsers - 1, userId);
    std::chrono::steady_clock::time_point recursiveEnd = std::chrono::steady_clock::now();

    result.iterativeNanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(
        iterativeEnd - iterativeStart).count();
    result.recursiveNanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(
        recursiveEnd - recursiveStart).count();
    result.algorithmsAgree = result.iterativeIndex == result.recursiveIndex;
    result.found = result.iterativeIndex != -1 && result.algorithmsAgree;

    if (result.found) {
        result.friendCount = dataset.friendCounts[result.iterativeIndex];
    }

    return result;
}

static long long averageSearchTime(const Dataset& dataset, int size, bool recursive) {
    const int targetCount = 3;
    const int trials = 1000;
    int targets[targetCount] = {
        dataset.userIds[0],
        dataset.userIds[size / 2],
        dataset.userIds[size - 1]
    };
    volatile int checksum = 0;

    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    for (int trial = 0; trial < trials; trial++) {
        for (int targetIndex = 0; targetIndex < targetCount; targetIndex++) {
            if (recursive) {
                checksum += binarySearchRecursive(
                    const_cast<int*>(dataset.userIds), 0, size - 1, targets[targetIndex]);
            } else {
                checksum += binarySearchIterative(
                    const_cast<int*>(dataset.userIds), size, targets[targetIndex]);
            }
        }
    }
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();

    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count()
        / (trials * targetCount);
}

BenchmarkResults runBenchmark(const Dataset& dataset) {
    BenchmarkResults results{};

    if (!dataset.loaded) {
        return results;
    }

    const int requestedSizes[BENCHMARK_SIZE_COUNT] = {100, 500, 1000, 2000, 3000, 4000};

    for (int i = 0; i < BENCHMARK_SIZE_COUNT; i++) {
        int size = requestedSizes[i];
        if (size > dataset.totalUsers) {
            continue;
        }

        int firstTarget = dataset.userIds[0];
        int middleTarget = dataset.userIds[size / 2];
        int lastTarget = dataset.userIds[size - 1];
        if (binarySearchIterative(const_cast<int*>(dataset.userIds), size, firstTarget)
                != binarySearchRecursive(const_cast<int*>(dataset.userIds), 0, size - 1, firstTarget)
            || binarySearchIterative(const_cast<int*>(dataset.userIds), size, middleTarget)
                != binarySearchRecursive(const_cast<int*>(dataset.userIds), 0, size - 1, middleTarget)
            || binarySearchIterative(const_cast<int*>(dataset.userIds), size, lastTarget)
                != binarySearchRecursive(const_cast<int*>(dataset.userIds), 0, size - 1, lastTarget)) {
            return results;
        }

        BenchmarkItem& item = results.items[results.count];
        item.inputSize = size;
        item.iterativeAverageNanoseconds = averageSearchTime(dataset, size, false);
        item.recursiveAverageNanoseconds = averageSearchTime(dataset, size, true);
        results.count++;
    }

    results.valid = true;
    return results;
}

static long long measureConfiguredSearch(const Dataset& dataset, int size, int target,
    int repetitions, bool recursive, volatile int& checksum) {
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    for (int trial = 0; trial < repetitions; trial++) {
        if (recursive) {
            checksum += binarySearchRecursive(const_cast<int*>(dataset.userIds), 0, size - 1, target);
        } else {
            checksum += binarySearchIterative(const_cast<int*>(dataset.userIds), size, target);
        }
    }
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count() / repetitions;
}

ConfiguredBenchmarkResults runConfiguredBenchmark(const Dataset& dataset,
    const int inputSizes[], int inputSizeCount, int target, int repetitions) {
    ConfiguredBenchmarkResults results{};
    results.repetitions = repetitions;

    if (!dataset.loaded || dataset.totalUsers == 0 || inputSizeCount < 1
        || inputSizeCount > MAX_CONFIGURED_BENCHMARK_SIZES || repetitions < 1) {
        return results;
    }

    volatile int checksum = 0;
    for (int i = 0; i < inputSizeCount; i++) {
        int size = inputSizes[i];
        if (size < 1 || size > dataset.totalUsers) {
            return results;
        }

        int iterativeIndex = binarySearchIterative(const_cast<int*>(dataset.userIds), size, target);
        int recursiveIndex = binarySearchRecursive(const_cast<int*>(dataset.userIds), 0, size - 1, target);
        if (iterativeIndex != recursiveIndex) {
            return results;
        }

        // Warm-up calls are deliberately outside the measured sections.
        for (int warmup = 0; warmup < 10; warmup++) {
            checksum += binarySearchIterative(const_cast<int*>(dataset.userIds), size, target);
            checksum += binarySearchRecursive(const_cast<int*>(dataset.userIds), 0, size - 1, target);
        }

        ConfiguredBenchmarkItem& item = results.items[results.count];
        item.inputSize = size;
        item.target = target;
        item.iterativeIndex = iterativeIndex;
        item.recursiveIndex = recursiveIndex;
        item.found = iterativeIndex != -1;

        // Alternate the first measured implementation to reduce order bias.
        if (i % 2 == 0) {
            item.iterativeAverageNanoseconds = measureConfiguredSearch(
                dataset, size, target, repetitions, false, checksum);
            item.recursiveAverageNanoseconds = measureConfiguredSearch(
                dataset, size, target, repetitions, true, checksum);
        } else {
            item.recursiveAverageNanoseconds = measureConfiguredSearch(
                dataset, size, target, repetitions, true, checksum);
            item.iterativeAverageNanoseconds = measureConfiguredSearch(
                dataset, size, target, repetitions, false, checksum);
        }
        results.count++;
    }

    results.valid = true;
    return results;
}
