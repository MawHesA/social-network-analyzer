#include "benchmark.h"

#include <cassert>

int main() {
    Dataset dataset{};
    dataset.loaded = true;
    dataset.totalUsers = 5;
    int ids[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < dataset.totalUsers; i++) dataset.userIds[i] = ids[i];

    int sizes[] = {3, 5};
    ConfiguredBenchmarkResults found = runConfiguredBenchmark(dataset, sizes, 2, 30, 10);
    assert(found.valid && found.count == 2);
    assert(found.items[0].found && found.items[0].iterativeIndex == 2);
    assert(found.items[1].found && found.items[1].recursiveIndex == 2);

    ConfiguredBenchmarkResults missing = runConfiguredBenchmark(dataset, sizes, 2, 50, 10);
    assert(missing.valid && !missing.items[0].found && missing.items[0].iterativeIndex == -1);
    assert(missing.items[1].found && missing.items[1].recursiveIndex == 4);
    return 0;
}
