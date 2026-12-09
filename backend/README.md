# Social Network Analyzer Backend

This C++17 backend loads the Facebook ego-network dataset, sorts original numeric User IDs with manual Insertion Sort, and compares iterative and recursive Binary Search through a REST API.

## Dataset

Manually download and extract the SNAP dataset, then place the extracted file here:

```text
backend/data/facebook_combined.txt
```

The dataset is deliberately not included in this repository. If it is absent, the server still starts and API endpoints report that the dataset is not loaded.

## Build

From the `backend` directory:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

The first CMake configuration downloads the lightweight `cpp-httplib` dependency, so it needs internet access. No library is used for dataset processing, sorting, or searching.

## Run

Start the server from `backend` so its relative dataset path resolves correctly:

```powershell
.\build\sna_server.exe
```

Run tests with:

```powershell
.\build\binary_search_test.exe
```

## Endpoints

- `GET /api/health`
- `GET /api/stats`
- `GET /api/users?limit=20&offset=0`
- `GET /api/users/search?id=USER_ID`
- `GET /api/benchmark`

Benchmark values are average nanoseconds per search over the same three actual dataset IDs for both algorithms. File loading and Insertion Sort are completed before timing begins.

## Complexity

| Case | Iterative | Recursive |
| --- | --- | --- |
| Best | O(1) | O(1) |
| Average | O(log n) | O(log n) |
| Worst | O(log n) | O(log n) |
| Auxiliary space | O(1) | O(log n) |
