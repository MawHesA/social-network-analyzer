# How to Run

See [Installation Guide](02-INSTALLATION-GUIDE.md) first if this is your first setup.

## First-time setup

1. Open the project root folder in VS Code.
2. Open **Terminal → New Terminal**.
3. Confirm the dataset path is exactly:

```text
social-network-analyzer/backend/data/facebook_combined.txt
```

4. In a terminal, configure and build the backend:

```powershell
cd backend
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

`cmake -S . -B build` reads `backend/CMakeLists.txt` and writes generated files into `backend/build`. `cmake --build build` compiles `sna_server.exe` and `binary_search_test.exe`.

5. Start the backend and keep this terminal open:

```powershell
.\build\sna_server.exe
```

With the dataset present, it reports the loaded user and edge counts, then listens at `http://localhost:8080`.

6. Open a **second** terminal. Install frontend dependencies and start Vite:

```powershell
cd frontend
npm.cmd install
npm.cmd run dev
```

`npm.cmd` is useful in PowerShell installations where execution policy blocks `npm.ps1`. On systems without that restriction, `npm install` and `npm run dev` are equivalent.

7. Open `http://localhost:5173` in a browser.

The tracked example configuration is `frontend/.env.example`. A local `frontend/.env` may set:

```env
VITE_API_URL=http://localhost:8080/api
```

If it is absent, the frontend has the same URL as a fallback.

## Later runs

After the first successful build, use two terminals:

```powershell
cd backend
cmake --build build
.\build\sna_server.exe
```

```powershell
cd frontend
npm.cmd run dev
```

## Tests and production frontend build

Run backend tests from `backend`:

```powershell
ctest --test-dir build --output-on-failure
```

Run frontend checks from `frontend`:

```powershell
npm.cmd run lint
npm.cmd run build
```

## Stop the servers

Focus a server terminal and press `Ctrl+C`. Do this once in the backend terminal and once in the Vite terminal.
