#include "binary_search.h"
#include "dataset.h"

#include <cassert>
#include <iostream>

static void checkSearches(int values[], int size, int target, int expectedIndex) {
    int iterative = binarySearchIterative(values, size, target);
    int recursive = binarySearchRecursive(values, 0, size - 1, target);
    assert(iterative == expectedIndex);
    assert(recursive == expectedIndex);
    assert(iterative == recursive);
}

static void checkInsertionSort() {
    int ids[] = {30, 10, 20};
    int counts[] = {3, 1, 2};
    insertionSort(ids, counts, 3);
    assert(ids[0] == 10 && counts[0] == 1);
    assert(ids[1] == 20 && counts[1] == 2);
    assert(ids[2] == 30 && counts[2] == 3);

    int sortedIds[] = {1, 2, 3};
    int sortedCounts[] = {10, 20, 30};
    insertionSort(sortedIds, sortedCounts, 3);
    assert(sortedIds[0] == 1 && sortedCounts[0] == 10);
    assert(sortedIds[2] == 3 && sortedCounts[2] == 30);

    int reverseIds[] = {3, 2, 1};
    int reverseCounts[] = {30, 20, 10};
    insertionSort(reverseIds, reverseCounts, 3);
    assert(reverseIds[0] == 1 && reverseCounts[0] == 10);
    assert(reverseIds[2] == 3 && reverseCounts[2] == 30);

    int oneId[] = {7};
    int oneCount[] = {70};
    insertionSort(oneId, oneCount, 1);
    assert(oneId[0] == 7 && oneCount[0] == 70);
}

int main() {
    int empty[1] = {0};
    checkSearches(empty, 0, 10, -1);

    int one[] = {5};
    checkSearches(one, 1, 5, 0);
    checkSearches(one, 1, 7, -1);

    int values[] = {10, 20, 30, 40, 50};
    checkSearches(values, 5, 10, 0);
    checkSearches(values, 5, 30, 2);
    checkSearches(values, 5, 50, 4);
    checkSearches(values, 5, 35, -1);
    checkInsertionSort();

    std::cout << "All Binary Search and Insertion Sort tests passed.\n";
    return 0;
}
