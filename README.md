# DevFlow

**A lightweight developer productivity command-line toolkit written in C++20.**

DevFlow is being developed as a cross-platform CLI for inspecting development environments and simplifying common project workflows. The first milestone is `devflow doctor`, which checks whether commonly used developer tools are available on `PATH` and reports their version strings.

> **Project status:** Early development (`0.1.0`). The initial environment doctor is implemented; the command surface and supported checks may evolve.

## Current features

- `devflow --help` — display available commands.
- `devflow --version` — display the program version.
- `devflow doctor` — check Git, CMake, GCC (`g++`), Clang (`clang++`), Python (`python`) and Node.js (`node`).
- Human-readable `PASS` and `WARN` results, with a summary.
- CMake-based build and CTest-based automated tests.

A missing tool is reported as a warning because not every developer needs every tool. DevFlow does not install, modify or configure any detected software.

## Requirements

- CMake 3.20 or newer.
- A C++20 compiler: GCC, Clang or MSVC.
- Git is recommended for cloning the repository.

## Build from source

### Windows (MinGW Makefiles)

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --config Release
```

Run the executable:

```powershell
.\build\devflow.exe --help
.\build\devflow.exe --version
.\build\devflow.exe doctor
```

### Linux / macOS

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/devflow --help
./build/devflow doctor
```

## Run tests

```bash
ctest --test-dir build --output-on-failure
```

## Design notes

- Tool commands are fixed in the source; user input is never interpolated into shell commands.
- The detector and report formatter are separated behind `include/devflow/doctor.hpp`.
- The first version uses standard-library facilities and the platform C runtime to invoke version commands.
- Detection is based on command exit status and non-empty output. It does not guarantee that a toolchain is fully configured or usable for every project.

See [CONTRIBUTING.md](CONTRIBUTING.md) for development guidelines and [docs/ROADMAP.md](docs/ROADMAP.md) for planned work.

## Contributing

Bug reports, focused pull requests and suggestions are welcome. Please include your operating system, compiler, CMake version, reproduction steps and relevant output when reporting a problem.

## License

DevFlow is released under the [MIT License](LICENSE).
