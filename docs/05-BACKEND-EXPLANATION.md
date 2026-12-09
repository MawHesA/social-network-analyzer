# Backend Explanation

The backend is C++17 code built with CMake. Its public headers are in `backend/include`; implementation files are in `backend/src`.

## Files

| File | Role |
| --- | --- |
| `src/main.cpp` | Creates `Dataset`, loads `data/facebook_combined.txt`, prints status, and starts the server. |
| `include/dataset.h` | Defines capacities, the `Dataset` struct, and dataset/sort declarations. |
| `src/dataset.cpp` | Initializes arrays, loads edges, tracks degrees, and runs Insertion Sort. |
| `include/binary_search.h` / `src/binary_search.cpp` | Declares and implements the two search functions. |
| `include/benchmark.h` / `src/benchmark.cpp` | Defines result structs, one-search timing, and benchmark runs. |
| `src/api.cpp` | Defines HTTP routes, CORS headers, input validation, and manually assembled JSON strings. |
| `tests/binary_search_test.cpp` | Tests searches and Insertion Sort with small fixture arrays. |

## Dataset storage

`Dataset` is a `struct`, a simple C++ record containing fixed-size arrays. `MAX_USERS` is 10,000. `userIds` and `friendCounts` have matching indexes: if `userIds[7]` is an ID, `friendCounts[7]` is that ID’s friendship degree.

The loader uses `ifstream` to read lines and `istringstream` to parse two integers. For each endpoint, a small helper scans the existing `userIds` array with a `for` loop, a `found` flag, and `break`. It either returns the existing index or appends a new ID with a zero friendship count. It checks capacity and returns a descriptive error if capacity is exceeded. Malformed lines are skipped.

For each valid edge, both endpoint degrees are incremented and `totalEdges` increases once. It treats an edge as a friendship, not a follower relationship. After loading, `insertionSort` moves each ID and its matching count together.

## Search and benchmark result structs

`SearchResult` includes ID, found state, matching indexes, degree when found, timings, and an agreement flag. `BenchmarkItem` contains an input size plus iterative and recursive averages. `BenchmarkResults` holds up to six items and a validity flag.

## API server

`api.cpp` uses the infrastructure library `cpp-httplib`; CORS permits `http://localhost:5173`. It has a small manual integer parser for query values and constructs JSON using `std::string`. There is no JSON library, database, authentication, or POST endpoint.

## C++ concepts used

- **Header guards** prevent repeated declarations when headers are included more than once.
- **Functions** split the work into load, sort, search, benchmark, and API functions.
- **References** such as `Dataset& dataset` let a function modify the same dataset record without copying its arrays.
- **Arrays and loops** store and process IDs without `std::vector`, `std::map`, or `std::sort`.
- **`const Dataset&`** lets benchmark/search code read the dataset without modifying it.
- **`std::chrono`** measures search execution time; details are in [Benchmark Explanation](08-BENCHMARK-EXPLANATION.md).

## CMake

`CMakeLists.txt` requires CMake 3.16, sets C++17, and uses `FetchContent` to download cpp-httplib version `v0.18.0` on first configure. It builds `sna_server` from five source files and `binary_search_test` from test, dataset, and search files. On Windows it links `ws2_32`. `enable_testing()` and `add_test()` make the test available through CTest.

See [API Reference](09-API-REFERENCE.md) for inputs and outputs.
