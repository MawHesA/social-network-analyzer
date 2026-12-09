# Algorithm Explanation

The project implements exactly two Binary Search functions in `backend/src/binary_search.cpp`. Both search the same sorted `userIds` array and return an index or `-1`.

## Why sorting is required

Binary Search only works when values are ascending. Before serving searches, the loader calls manual Insertion Sort on `userIds` and `friendCounts` together. Keeping those arrays aligned means a found index also identifies the correct friendship degree.

## Iterative Binary Search

`binarySearchIterative(int arr[], int size, int target)` uses a `while (low <= high)` loop.

```text
low = 0
high = size - 1
while low <= high
  mid = (low + high) / 2
  if arr[mid] equals target: return mid
  if arr[mid] is less than target: low = mid + 1
  otherwise: high = mid - 1
return -1
```

`low` and `high` mark the still-possible range. `mid` chooses its middle. Each unsuccessful comparison discards about half the remaining positions. The function stores only `low`, `high`, and `mid`, so its auxiliary space is O(1).

## Recursive Binary Search

`binarySearchRecursive(int arr[], int low, int high, int target)` performs the same comparison but calls itself with the left or right half.

```text
if low > high: return -1
mid = (low + high) / 2
if arr[mid] equals target: return mid
if arr[mid] is less than target
  return search(arr, mid + 1, high, target)
return search(arr, low, mid - 1, target)
```

The base case is `low > high`: the range is empty, so the ID is absent. The call stack grows once per halving step, so auxiliary space is O(log n).

## Illustrative example

For the sorted illustrative IDs `[10, 20, 30, 40, 50]`, search for `40`:

1. `low=0`, `high=4`, `mid=2`; the middle ID is `30`.
2. `30` is smaller than `40`, so the next range is indexes 3 through 4.
3. `mid=3`; the ID is `40`, so index 3 is returned.

These are illustrative IDs, not claims about a particular dataset record.

## Complexity

| Case | Iterative | Recursive |
| --- | --- | --- |
| Best (middle value matches) | O(1) | O(1) |
| Average | O(log n) | O(log n) |
| Worst | O(log n) | O(log n) |
| Auxiliary space | O(1) | O(log n) |

The implementation’s tests cover empty, single-element, first, middle, last, and absent targets, and assert that both implementations agree. See `backend/tests/binary_search_test.cpp`.
