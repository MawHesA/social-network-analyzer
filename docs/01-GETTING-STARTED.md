# Getting Started

Social Network Analyzer is a local two-part application. The C++ backend reads a local edge-list dataset and exposes a REST API. The React frontend calls that API and displays the returned information.

Before running it, ensure the dataset exists at:

```text
backend/data/facebook_combined.txt
```

The application has two local addresses:

| Service | Address |
| --- | --- |
| React frontend | `http://localhost:5173` |
| C++ API | `http://localhost:8080/api` |

Start with [Installation Guide](02-INSTALLATION-GUIDE.md), then follow [How to Run](03-HOW-TO-RUN.md). For application usage, see the [User Manual](13-USER-MANUAL.md).

## What is included

- Manual Insertion Sort for the ID and friendship-degree arrays.
- One iterative and one recursive Binary Search function.
- API endpoints for health, statistics, users, searches, and benchmarks.
- A dashboard, user explorer, algorithm comparison, performance analysis, and about page.

The project does not provide usernames, profiles, follower counts, authentication, a database, or a graph traversal feature.
