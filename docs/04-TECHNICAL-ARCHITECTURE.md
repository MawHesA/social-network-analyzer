# Technical Architecture

The application has a browser frontend and a local C++ backend. They communicate only through HTTP JSON responses.

```mermaid
flowchart LR
  D[facebook_combined.txt] --> L[dataset.cpp\nloadDataset]
  L --> S[Insertion Sort\nuserIds + friendCounts]
  S --> B[C++ API server\ncpp-httplib]
  B -->|JSON over HTTP| A[Axios service]
  A --> R[React pages]
  R --> V[Tables, status badges, SVG chart]
```

## Startup and data flow

1. `main.cpp` calls `loadDataset` with `data/facebook_combined.txt`.
2. `dataset.cpp` reads each text line as two integer IDs. It uses fixed arrays and a direct loop through stored IDs to add each unique ID and increment both endpoints’ friendship counts.
3. The backend sorts `userIds` and `friendCounts` together through Insertion Sort.
4. `api.cpp` starts cpp-httplib on `localhost:8080` and serves `/api/...` routes.
5. The Axios service in `frontend/src/services/api.js` calls those routes, using `VITE_API_URL` or its localhost fallback.
6. React renders loading, error, empty, and data states. The benchmark page sends actual returned values into the custom SVG chart.

## Responsibilities

| Layer | Responsibility |
| --- | --- |
| C++ backend | Dataset loading, degree counting, sorting, searches, timing, and JSON responses. |
| React frontend | Navigation, forms, data tables, explanatory content, and chart rendering. |
| Vite | Local frontend development server and production build tool. |
| Dataset file | Local undirected friendship edge list. |

## Boundaries

Binary Search is not implemented in JavaScript. The frontend does not invent data when the API fails. The backend does not serve frontend files; run the Vite server separately.

For implementation details, see [Backend Explanation](05-BACKEND-EXPLANATION.md) and [Frontend Explanation](06-FRONTEND-EXPLANATION.md).
