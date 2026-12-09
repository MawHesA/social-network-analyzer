# UI and Feature Guide

The UI is a responsive, developer-tool-style interface with a sidebar, page header, status badges, tables, and restrained red accents.

## Shared interface

- **Sidebar:** Dashboard, User Explorer, Algorithm Comparison, Performance Analysis, and About Project links. The active link has a red accent.
- **Header:** current page heading, breadcrumb text, backend connection status, and dataset status. On narrow screens, a menu button opens the sidebar.
- **Footer:** project, course, and dataset attribution.
- **Status badges:** backend status comes from `/health`; dataset status comes from its `datasetLoaded` value.

## Dashboard

The Dashboard requests `/stats` when it opens. It shows total users, total friendship edges, and whether the dataset loaded. It also explains the edge-list file and provides links to other work areas and the official dataset source.

## User Explorer

The search form accepts a numeric User ID. Press **Enter** or select **Search** to request `/users/search?id=...`. A found result shows its friendship degree and both implementation timings. **Clear** resets the input and result. Non-numeric input shows a local validation message without calling the API.

The table requests ten records at a time through `/users?limit=10&offset=...`. **Previous**, **Next**, and **Refresh** are functional; table data is not loaded all at once.

## Algorithm Comparison

This page is explanatory. It shows simplified pseudocode and the documented complexity of both implementations. Its **Compare one User ID** form is the same live backend search component used by User Explorer, so both displayed times originate from one `/users/search` response.

## Performance Analysis

On load, this page requests `/benchmark`. **Refresh measurements** requests it again. A successful response displays its actual results in a table and a two-line SVG chart. Hovering a chart point in supporting browsers exposes its native SVG tooltip. When the endpoint fails or returns no rows, the page shows an informative state instead of synthetic points.

## About Project

Contains concise academic scope, technology, algorithm, dataset, and source information. It does not include unverified team or course-person details.

## Accessibility and responsive behavior

Inputs have labels, interactive controls use buttons or links, focus-visible styling is present, and loading/error text uses `role="status"` or `role="alert"` where applicable. Tables scroll horizontally on smaller screens; the sidebar collapses under 780px.
