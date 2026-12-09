# Social Network Analyzer

## Project Overview

Social Network Analyzer is an academic project for the Analysis of Algorithm Complexity course. It analyzes a social-network dataset and compares iterative and recursive Binary Search implementations.

## Technology Stack

- React
- Vite
- JavaScript
- C++
- REST API

## Architecture Rules

- Keep frontend and backend separated.
- React handles the user interface and visualization.
- C++ handles algorithms, dataset processing, and benchmarking.
- Communicate through a REST API.

## Backend Development Rules

- Use beginner-friendly C++ with fixed-size arrays, ordinary loops, and functions.
- Use manual Insertion Sort and implement exactly two Binary Search functions.
- Do not use `vector`, `set`, `map`, unordered containers, `std::sort`, or built-in search algorithms for dataset processing.
- Do not use Bubble Sort, Selection Sort, or advanced algorithms.
- Avoid overengineering; code must be easy to explain during a university presentation.
- Keep frontend and backend separated.

## Algorithm Rules

- Implement iterative and recursive Binary Search in C++.
- Both implementations must search the same sorted dataset.
- Measure algorithm execution time in the backend.
- Do not implement Binary Search in React.
- Do not fabricate benchmark results.

## Dataset Rules

- Use original numeric User IDs.
- Friendship connections can be used to calculate the number of friends.
- Never call a friendship count a follower count.
- Never invent usernames or real names.

## Code Quality Rules

- Write modular and readable code.
- Use reusable components when appropriate.
- Avoid unnecessary dependencies and excessive abstractions.
- Avoid duplicated code and keep naming consistent.
- Do not modify unrelated files.
- Inspect existing code before making changes.

## Development Workflow

Before implementing a feature:

1. Inspect relevant files.
2. Understand the existing architecture.
3. Plan the changes.
4. Implement only what is required.
5. Run lint and build checks.
6. Report what changed and any remaining issues.
