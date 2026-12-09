# Frontend Explanation

The frontend is a React application created by Vite. `main.jsx` mounts React in `StrictMode`, wraps it in `BrowserRouter`, and imports the global CSS.

## Routing and layout

`App.jsx` puts the routes inside `AppShell` and redirects unknown paths to `/`.

| Path | Component |
| --- | --- |
| `/` | `Dashboard` |
| `/users` | `UserExplorer` |
| `/comparison` | `AlgorithmComparison` |
| `/performance` | `PerformanceAnalysis` |
| `/about` | `AboutProject` |

`AppShell` uses `useLocation` to choose the heading and breadcrumb text. It checks `/health` whenever the route changes and passes the result into the backend and dataset status badges. `Sidebar` contains the five navigation links and becomes a collapsible overlay below 780px.

## API and asynchronous state

`services/api.js` creates one Axios client with a 10-second timeout. Its base URL is `VITE_API_URL` or `http://localhost:8080/api`. Exported functions call only the implemented endpoints: `getHealth`, `getStats`, `getUsers`, `searchUser`, and `getBenchmark`.

The `useApiResource` hook owns `data`, `error`, and `loading` state for pages that fetch a resource on load. `StateMessage.jsx` supplies loading, error/retry, and empty messages. Failed requests throw an error with the backend JSON `error` field when available; no fallback data is created.

## Pages and reusable components

- **Dashboard** calls `getStats`, shows total users/edges and dataset status, and links to work areas.
- **User Explorer** uses `getUsers(10, offset)` and Previous/Next controls. `UserSearch` searches an entered integer ID.
- **Algorithm Comparison** contains explanatory pseudocode and complexity tables, then reuses `UserSearch` for a real comparison request.
- **Performance Analysis** calls `getBenchmark`, renders returned values in a table, and passes them to `BenchmarkChart`.
- **About Project** contains static, source-backed academic and dataset information.

`UserSearch` validates that the input is an integer before sending `searchUser`. Its result uses `found`, `friendCount`, `iterativeNanoseconds`, and `recursiveNanoseconds` from the backend.

## Styling and visualization

`index.css` is the active global stylesheet. It provides the neutral GitHub-inspired layout, red accent colors, focus styling, table overflow handling, and the mobile breakpoint. `App.css` exists in the project but is not imported by the current application.

`BenchmarkChart` is an SVG component, not a third-party chart library. It derives a maximum value from actual returned measurements, draws two lines, and puts each value in a native SVG `<title>` tooltip.
