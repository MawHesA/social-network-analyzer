# Troubleshooting

## A command is “not recognized”

**Symptoms:** `node`, `npm`, `g++`, `cmake`, or `git` is not recognized.

**Cause:** The relevant tool is missing or its installation folder is not on `PATH`.

**Solution:** Install the tool from the official links in [Installation Guide](02-INSTALLATION-GUIDE.md). Close every terminal, open a new one, and run its `--version` command again. For MinGW-w64, ensure its `bin` directory is in `PATH`.

## PowerShell blocks `npm`

**Symptoms:** `npm.ps1 cannot be loaded because running scripts is disabled`.

**Solution:** Use the Windows command wrapper from the frontend folder:

```powershell
npm.cmd install
npm.cmd run dev
```

## `node_modules` or Vite is missing

**Symptoms:** imports cannot be resolved, or Vite is not found.

**Solution:** Run this inside `frontend`:

```powershell
npm.cmd install
npm.cmd run dev
```

Then verify `http://localhost:5173` opens.

## CMake cannot find a compiler or configuration fails

**Symptoms:** CMake reports no C++ compiler, or the first configure fails while fetching cpp-httplib.

**Solution:** Verify `g++ --version` and `cmake --version`. Install/add a C++17 compiler to `PATH`. For the initial cpp-httplib fetch, connect to the internet and rerun:

```powershell
cd backend
cmake -S . -B build -G "MinGW Makefiles"
```

If you use a different generator, use the generator supported by your installed compiler; do not mix an existing build directory made by another generator.

## Backend will not start or port 8080 is in use

**Symptoms:** `sna_server.exe` exits or another program already uses port 8080.

**Solution:** Close an earlier backend terminal with `Ctrl+C`. To identify a listener on Windows:

```powershell
netstat -ano | findstr 8080
```

Only stop a process after confirming it is the old project server. Restart `sna_server.exe` from the `backend` directory.

## Dataset file not found

**Symptoms:** `/api/health` shows `datasetLoaded:false` and a file-not-found message; user and benchmark endpoints return 503.

**Solution:** Extract the official download and verify this exact path:

```text
backend/data/facebook_combined.txt
```

Start the executable while the terminal is in `backend`, not in `backend/build`.

## Frontend cannot connect to backend / CORS error

**Symptoms:** Header reports backend unavailable; pages show a connection error.

**Solution:** Start `sna_server.exe` first, then check `http://localhost:8080/api/health`. Confirm `frontend/.env` has `VITE_API_URL=http://localhost:8080/api` if you created it, then restart Vite after changing the file. The backend already allows the Vite origin `http://localhost:5173`.

## API returns an error or charts show no data

**Symptoms:** Error message on the page, no user rows, or no chart.

**Solution:** Check `/api/health` and `/api/stats` first. Dataset-dependent endpoints require `datasetLoaded:true`. Verify `limit` is 1–100 and `offset` is non-negative. Benchmark results are unavailable when loading failed or search consistency verification fails; the frontend intentionally does not generate substitute values.

## Build checks fail

Run the correct commands from the correct folders:

```powershell
cd backend
ctest --test-dir build --output-on-failure

cd ..\frontend
npm.cmd run lint
npm.cmd run build
```
