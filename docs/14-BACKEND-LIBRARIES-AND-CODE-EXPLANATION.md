# Backend Libraries and Code Explanation

This document matches the current beginner-friendly backend implementation. Dataset processing uses fixed arrays and an ordinary `for` loop to detect duplicate IDs; it does not use a Hash Table.

## Backend source map

| File | Responsibility |
| --- | --- |
| `src/main.cpp` | Loads the dataset and starts the HTTP server. |
| `src/dataset.cpp` | Duplicate checking, degree counting, Insertion Sort, and file loading. |
| `src/binary_search.cpp` | Iterative and recursive Binary Search. |
| `src/benchmark.cpp` | Search timing and benchmarks. |
| `src/api.cpp` | HTTP routes, CORS, validation, and JSON text. |
| `tests/binary_search_test.cpp` | Assertion-based algorithm tests. |

```mermaid
flowchart TD
  M[main] --> L[loadDataset]
  L --> I[initializeDataset]
  L --> F[findOrAddUser: array scan]
  L --> S[Insertion Sort]
  M --> A[runApiServer]
  A --> Q[REST API handlers]
  Q --> U[searchUser]
  Q --> B[runBenchmark]
  U --> BS[Both Binary Search functions]
  B --> BS
```

## Headers and libraries

There are 10 unique headers in project-owned backend code.

| Header | Type | Used for | Files |
| --- | --- | --- | --- |
| `"dataset.h"` | Project header | `Dataset`, array capacities, loading, and sort declarations. | main, dataset, API, benchmark header, tests |
| `"binary_search.h"` | Project header | The two Binary Search declarations. | search implementation, benchmark, tests |
| `"benchmark.h"` | Project header | Search/benchmark result structs and declarations. | benchmark, API |
| `<iostream>` | Standard C++ | `std::cout` console messages. | main, tests |
| `<fstream>` | Standard C++ | `std::ifstream` file input. | dataset |
| `<sstream>` | Standard C++ | `std::istringstream` line parsing. | dataset |
| `<string>` | Standard C++ | `std::string`, `empty`, `size`, `to_string`. | dataset header, API |
| `<chrono>` | Standard C++ | `steady_clock`, `duration_cast`, nanoseconds. | benchmark |
| `<cassert>` | Standard C++ | `assert` test checks. | tests |
| `<httplib.h>` | Third-party cpp-httplib | `Server`, `Request`, `Response`, routes, `listen`. | API |

All standard headers come with the C++ compiler. cpp-httplib is downloaded at CMake configuration time by `FetchContent` from tag `v0.18.0`; no JSON library is used. JSON responses are built with strings. The backend does not use `vector`, `map`, `set`, `unordered_map`, `std::sort`, or a Hash Table.

## Dataset structure

```cpp
const int MAX_USERS = 10000;

struct Dataset {
    int userIds[MAX_USERS];
    int friendCounts[MAX_USERS];
    int totalUsers;
    int totalEdges;
    bool loaded;
    std::string errorMessage;
};
```

`userIds[i]` and `friendCounts[i]` are parallel arrays. For example, if `userIds[8]` is an ID, `friendCounts[8]` is its friendship degree. `totalUsers` says how many array entries are meaningful. `loaded` and `errorMessage` tell the API whether usable data exists.

## C++ syntax used

| Syntax | Actual example | Meaning here |
| --- | --- | --- |
| `struct` | `struct Dataset` | Groups related fields. |
| `int`, `long long`, `bool` | `int totalUsers`, `long long parsed`, `bool found` | Numeric values and true/false state. |
| `const` | `const Dataset& dataset` | The function may read but not modify through that reference. |
| `&` | `Dataset& dataset` | A reference: the function works on the caller's same struct. |
| `static` | `static int findOrAddUser(...)` | File-private helper function. |
| `for`, `while` | loader scan / Binary Search | Repetition. |
| `break` | `findOrAddUser` | Stops scanning after an existing ID is found. |
| `continue` | malformed-line path | Skips to the next input line. |
| `return` | `return -1;` | Ends a function and supplies a result. |
| `static_cast<int>` | `static_cast<int>(text.size())` | Explicit numeric conversion during API parsing. |

`void` functions change passed references or perform work without returning a value. `int` functions commonly return an index or `-1`; `bool` functions report success/failure. Function declarations in headers describe a callable function; function calls, such as `loadDataset(dataset, datasetPath)`, execute it.

## Dataset loading, step by step

`loadDataset` in `src/dataset.cpp` first calls `initializeDataset`, then opens the supplied filename with `std::ifstream`. If `is_open()` is false, it records an error and returns `false`.

For every input line, `std::getline` obtains text and `std::istringstream` tries to read two IDs. This condition skips malformed lines:

```cpp
if (!(lineStream >> firstUserId >> secondUserId)) {
    continue;
}
```

The helper below replaces the previous Hash Table implementation:

```cpp
static int findOrAddUser(Dataset& dataset, int userId) {
    bool found = false;
    int userIndex = -1;

    for (int i = 0; i < dataset.totalUsers; i++) {
        if (dataset.userIds[i] == userId) {
            found = true;
            userIndex = i;
            break;
        }
    }

    if (!found) {
        if (dataset.totalUsers >= MAX_USERS) {
            return -1;
        }
        userIndex = dataset.totalUsers;
        dataset.userIds[userIndex] = userId;
        dataset.friendCounts[userIndex] = 0;
        dataset.totalUsers++;
    }
    return userIndex;
}
```

Line-by-line: `found` starts false because the scan has not seen the ID. `userIndex` begins at `-1`, the failure value. The `for` loop checks every already stored ID. A match sets the flag, saves its index, and `break` stops the loop. If no match is found, capacity is checked before storing the ID at the next free array position, setting its degree to zero, and increasing `totalUsers`. The returned index lets the loader increment the correct degree.

For each valid friendship pair, `loadDataset` calls the helper twice, increments both matching counts, and increments `totalEdges` once. It then calls `insertionSort(userIds, friendCounts, totalUsers)`. The sort moves an ID and its count together, so searching a sorted ID still reaches its correct degree.

## Every named function

There are 18 named function bodies in application and test code. API handler lambdas are listed separately below.

| Function and signature | Purpose, parameters, return, and relationships |
| --- | --- |
| `int main()` | Creates `Dataset dataset`, calls `loadDataset(dataset, "data/facebook_combined.txt")`, prints the outcome, calls `runApiServer(dataset)`, then returns `0` only after server listening ends. |
| `void initializeDataset(Dataset& dataset)` | Sets `totalUsers`/`totalEdges` to 0, `loaded` false, and the initial error text. Called by `loadDataset` at start and after capacity failure. |
| `static int findOrAddUser(Dataset& dataset, int userId)` | Uses `found`, `userIndex`, a `for` loop, `if`, and `break` to find a duplicate or append a new ID. Returns its index, or `-1` at capacity. Called twice per valid edge. |
| `void insertionSort(int userIds[], int friendCounts[], int size)` | Stores `keyId` and `keyFriendCount`, shifts larger pairs right in a `while`, then inserts the pair. Called after loading and by tests. |
| `bool loadDataset(Dataset& dataset, const std::string& filename)` | Initializes, opens/parses file, adds IDs, increments degree/edge counts, sorts, marks loaded, and returns true. Returns false for missing file/capacity failure. Called by main. |
| `int binarySearchIterative(int arr[], int size, int target)` | Uses `low`, `high`, `mid`, and a `while` loop. Returns the matching index or `-1`. Called by searches, benchmarks, and tests. |
| `int binarySearchRecursive(int arr[], int low, int high, int target)` | Uses base case `low > high`, midpoint comparison, and self-calls on one half. Returns index or `-1`. Same callers as iterative version. |
| `SearchResult searchUser(const Dataset& dataset, int userId)` | Measures one iterative and one recursive search, stores indexes/timings/agreement, and reads degree when found. Called by `/api/users/search`. |
| `static long long averageSearchTime(const Dataset& dataset, int size, bool recursive)` | Times 1,000 repetitions of first/middle/last target searches for the selected implementation. Returns total nanoseconds divided by 3,000. Called by `runBenchmark`. |
| `BenchmarkResults runBenchmark(const Dataset& dataset)` | Skips unavailable sizes; verifies both searches agree; records average iterative/recursive times for six configured sizes. Called by `/api/benchmark`. |
| `static void addCorsHeaders(httplib::Response& response)` | Adds Vite-origin, GET/OPTIONS, and Content-Type CORS headers. Used by JSON, OPTIONS, and error paths. |
| `static void sendJson(httplib::Response& response, const std::string& body, int status = 200)` | Adds CORS, HTTP status, and `application/json` content. Used by every JSON route response. |
| `static std::string boolJson(bool value)` | Returns the JSON tokens `true` or `false` as strings. Used by health, stats, and search handlers. |
| `static bool parseInteger(const std::string& text, int& value)` | Checks optional minus, all digits, and signed-int range; writes through `value` and returns true only on success. Used for pagination and search ID. |
| `void runApiServer(Dataset& dataset)` | Constructs `httplib::Server`, registers handlers, sets error handler, and runs `listen("localhost", 8080)`. Called by main. |
| `static void checkSearches(int values[], int size, int target, int expectedIndex)` | Runs both searches and uses three assertions for expected results and agreement. Called by test main. |
| `static void checkInsertionSort()` | Tests unsorted, sorted, reverse-sorted, and one-element arrays, including paired counts. Called by test main. |
| test `int main()` | Executes all test fixtures, prints success text, and returns 0. Registered with CTest. |

### API handler functions

`runApiServer` also registers seven anonymous lambdas:

1. `OPTIONS /.*`: calls `addCorsHeaders` and returns status 204.
2. `GET /api/health`: returns `status`, `datasetLoaded`, and optional load `message`.
3. `GET /api/stats`: returns loading state, `totalUsers`, and `totalFriendshipEdges`.
4. `GET /api/users`: validates `limit`/`offset`, then returns user ID and degree records from the sorted arrays.
5. `GET /api/users/search`: validates `id`, calls `searchUser`, then returns indexes, times, found state, and degree when found.
6. `GET /api/benchmark`: calls `runBenchmark` and returns actual result items with unit `nanoseconds`.
7. Error handler: turns unmatched routes into JSON status 404 and otherwise preserves intentional error responses while adding CORS headers.

## Algorithms

Insertion Sort is preprocessing. For every `i` from 1 onward, it saves the current ID/count pair, shifts larger prior pairs right, and inserts the pair into its correct location. It is separate from the search benchmark.

Both Binary Search functions require sorted IDs. They compare `arr[mid]` to the target and discard half of the remaining interval on an unsuccessful comparison.

| Algorithm | Best | Average | Worst | Auxiliary space |
| --- | --- | --- | --- | --- |
| Iterative Binary Search | O(1) | O(log n) | O(log n) | O(1) |
| Recursive Binary Search | O(1) | O(log n) | O(log n) | O(log n) call stack |

## Benchmark timing

The project uses `<chrono>`, `std::chrono::steady_clock`, `steady_clock::now()`, `duration_cast<std::chrono::nanoseconds>`, and `.count()`. It does not use `high_resolution_clock`, `system_clock`, microseconds, or milliseconds.

`searchUser` measures the time between timestamps immediately around each Binary Search call. `averageSearchTime` measures its nested loop containing 1,000 trials and three targets, then divides the total by `trials * targetCount` (3,000). Its `volatile int checksum` consumes every returned index. The measured loop includes its loop/branch/checksum overhead; it does not include file reading, duplicate checking, degree counting, Insertion Sort, JSON construction, or network transfer because those operations happen outside its timestamps.

## API behavior

The server listens at `http://localhost:8080`; API routes are under `/api`. It permits the frontend origin `http://localhost:5173`.

| Endpoint | Success data | Important errors |
| --- | --- | --- |
| `GET /api/health` | server status and dataset status | none for normal status report |
| `GET /api/stats` | loaded flag, user total, friendship-edge total | unavailable data is represented in the body |
| `GET /api/users?limit=20&offset=0` | paginated `userId` / `friendCount` entries | 400 invalid pagination; 503 dataset absent |
| `GET /api/users/search?id=0` | ID, found, indexes, nanosecond times, optional degree | 400 invalid/missing ID; 503 absent data; 500 disagreement |
| `GET /api/benchmark` | unit and actual averaged values | 503 absent data; 500 failed agreement check |

## CMake

`CMakeLists.txt` requires CMake 3.16, sets C++17 with extensions off, uses `FetchContent` to obtain cpp-httplib `v0.18.0`, builds `sna_server` from the five application sources, links `httplib::httplib` (and `ws2_32` on Windows), then creates/registers `binary_search_test`.

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
ctest --test-dir build --output-on-failure
```

CMake creates build instructions; the compiler turns source into executables; CTest runs the registered test executable.

## Whole-program flow

1. `main` creates a Dataset and calls the loader.
2. The loader reads edges, scans the `userIds` array to avoid duplicate records, counts both endpoints, and sorts ID/count pairs.
3. `runApiServer` registers routes and listens.
4. A frontend GET request matches a lambda.
5. The lambda reads data or calls search/benchmark code, creates a JSON string, and sends it with CORS headers.

For related project documentation, see [Backend Explanation](05-BACKEND-EXPLANATION.md), [API Reference](09-API-REFERENCE.md), and [Benchmark Explanation](08-BENCHMARK-EXPLANATION.md).
