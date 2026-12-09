# Social Network Analyzer

An academic web application for exploring the Stanford SNAP Facebook Ego Network dataset and comparing iterative and recursive Binary Search.

## Objectives

- Load friendship edges from a local dataset file.
- Extract and sort original numeric user IDs with manual Insertion Sort.
- Search the same sorted IDs with two Binary Search implementations.
- Show real API data and measured search timings in a React interface.

## Main features

- Dataset dashboard with backend-provided statistics.
- Paginated user explorer and User ID search.
- Algorithm comparison with complexity explanations.
- Backend benchmark table and SVG chart.
- Dataset/backend status and error states.

## Technology

- Frontend: React, Vite, React Router, Axios
- Backend: C++17, CMake, cpp-httplib
- Dataset: Stanford SNAP Facebook Ego Network

## Architecture

```text
React + Vite  →  REST API (localhost:8080/api)  →  C++ backend  →  facebook_combined.txt
```

## Windows one-click setup

Prerequisites: Git, Node.js LTS (includes npm), CMake, and a C++17 MinGW-w64 toolchain with `g++` and `mingw32-make` on `PATH`.

```arduino
git clone <repository-url>
cd social-network-analyzer
setup.bat
run.bat
```

`setup.bat` downloads/extracts the SNAP dataset when needed, installs frontend packages, and builds the backend. `run.bat` starts the backend and frontend in separate windows, then opens `http://localhost:5173`. Run `stop.bat` to stop only windows started by `run.bat`.

Common errors: ensure ports 8080 and 5173 are free, rerun `setup.bat` after installing a missing prerequisite, and check that CMake can download cpp-httplib on first setup.

## Manual quick start

Place the downloaded dataset at `backend/data/facebook_combined.txt`, then run the backend in one terminal:

```powershell
cd backend
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\sna_server.exe
```

Run the frontend in a second terminal:

```powershell
cd frontend
npm.cmd install
npm.cmd run dev
```

Open `http://localhost:5173`.

## Screenshots

Screenshots have not been added to this repository. Add project screenshots here when available.

## Documentation

- [Getting started](docs/01-GETTING-STARTED.md)
- [Installation guide](docs/02-INSTALLATION-GUIDE.md)
- [How to run](docs/03-HOW-TO-RUN.md)
- [Technical architecture](docs/04-TECHNICAL-ARCHITECTURE.md)
- [Backend explanation](docs/05-BACKEND-EXPLANATION.md)
- [Frontend explanation](docs/06-FRONTEND-EXPLANATION.md)
- [Algorithm explanation](docs/07-ALGORITHM-EXPLANATION.md)
- [Benchmark explanation](docs/08-BENCHMARK-EXPLANATION.md)
- [API reference](docs/09-API-REFERENCE.md)
- [Dataset explanation](docs/10-DATASET-EXPLANATION.md)
- [UI and feature guide](docs/11-UI-AND-FEATURE-GUIDE.md)
- [Troubleshooting](docs/12-TROUBLESHOOTING.md)
- [User manual](docs/13-USER-MANUAL.md)
- [Backend libraries and code explanation](docs/14-BACKEND-LIBRARIES-AND-CODE-EXPLANATION.md)
