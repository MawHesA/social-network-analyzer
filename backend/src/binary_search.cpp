#include "binary_search.h"

// Binary Search halves the remaining sorted search area each comparison, so it is O(log n).
int binarySearchIterative(int arr[], int size, int target) {
    int low = 0;
    int high = size - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    // The iterative version stores only a few variables, so its auxiliary space is O(1).
    return -1;
}

// Each recursive call halves the range. The calls use O(log n) stack space.
int binarySearchRecursive(int arr[], int low, int high, int target) {
    if (low > high) {
        return -1;
    }

    int mid = (low + high) / 2;

    if (arr[mid] == target) {
        return mid;
    } else if (arr[mid] < target) {
        return binarySearchRecursive(arr, mid + 1, high, target);
    }

    return binarySearchRecursive(arr, low, mid - 1, target);
}
