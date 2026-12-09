# Installation Guide for Windows

This guide assumes you are new to programming tools. Install the required tools before opening the project.

## Required tools

| Tool | Why it is needed | Official download |
| --- | --- | --- |
| Git | Downloads/clones source code and tracks changes. | [git-scm.com](https://git-scm.com/download/win) |
| Visual Studio Code | Editor and integrated terminal. | [code.visualstudio.com](https://code.visualstudio.com/) |
| Node.js LTS | Runs npm and the Vite development server. | [nodejs.org](https://nodejs.org/) |
| C++ compiler with C++17 support | Compiles the backend. This project was tested with MinGW-w64 `g++`. | [MSYS2](https://www.msys2.org/) or a MinGW-w64 distribution |
| CMake 3.16 or newer | Generates build files and fetches cpp-httplib. | [cmake.org](https://cmake.org/download/) |

React and Vite are **not** installed separately. `npm install` reads `frontend/package.json` and installs the exact project dependencies.

## Optional tools

- A GitHub account is useful if you want to clone or publish a repository, but it is not needed to run a folder already on your computer.
- A browser such as Chrome, Edge, or Firefox is needed to view the local frontend.

## Install and verify

1. Install Git with its default options. During installation, allow Git to be used from the command line.
2. Install VS Code with the **Add to PATH** option if offered.
3. Install the Node.js **LTS** release. It includes npm.
4. Install a C++17-capable compiler. If using MinGW-w64, add its `bin` folder to your Windows `PATH` environment variable.
5. Install CMake and select **Add CMake to the system PATH** if offered.
6. Close and reopen PowerShell or the VS Code terminal, then run:

```powershell
git --version
node --version
npm --version
g++ --version
cmake --version
```

Each command should print a version number. For example, `node --version` might print `v22.x.x`; exact versions can differ. If PowerShell says a command is “not recognized,” see [Troubleshooting](12-TROUBLESHOOTING.md).

## Get the project

If you have a repository URL, use Git:

```powershell
git clone YOUR-REPOSITORY-URL
cd social-network-analyzer
```

Otherwise, open the existing `social-network-analyzer` folder in VS Code using **File → Open Folder**.

## Dataset and first dependency download

Download and extract the Stanford SNAP file manually, then copy `facebook_combined.txt` to `backend/data/`. CMake downloads `cpp-httplib` the first time it configures the backend, so that first configuration needs internet access. The dataset itself is local and is not downloaded by this project.

Continue with [How to Run](03-HOW-TO-RUN.md).
