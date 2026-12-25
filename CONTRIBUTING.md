# Contributing to DevFlow

Thanks for considering a contribution.

## Before opening an issue

- Search existing issues to avoid duplicates.
- Include your operating system and version.
- Include compiler and CMake versions where relevant.
- Provide exact reproduction steps and expected versus actual behaviour.
- Remove personal information, access tokens and other secrets from logs.

## Development setup

1. Install CMake 3.20+ and a C++20 compiler.
2. Configure with `cmake -S . -B build` (on Windows with MinGW, add `-G "MinGW Makefiles"`).
3. Build with `cmake --build build`.
4. Run tests with `ctest --test-dir build --output-on-failure`.

## Pull requests

- Keep changes focused and explain the problem being solved.
- Add or update tests for behaviour changes.
- Keep the project warning-clean on supported compilers.
- Update documentation when commands or user-visible behaviour change.
- Do not add dependencies without explaining their value and maintenance cost.
- Never commit secrets, generated build directories or local machine configuration.

By submitting a contribution, you agree that it may be distributed under the project's MIT license.
