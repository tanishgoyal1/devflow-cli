# Roadmap

This roadmap describes intentions, not guarantees. Priorities may change based on user feedback and maintenance capacity.

## 0.1.x — Environment doctor

- [x] Basic command-line interface (`help`, `version`, `doctor`).
- [x] Detect common developer tools on `PATH`.
- [x] Print a concise status report.
- [x] Add CMake and CTest setup.
- [ ] Verify builds on Windows, Linux and macOS using CI.
- [ ] Improve platform-specific executable detection and version parsing.
- [ ] Add structured JSON output.

## 0.2.x — Project inspection

- [ ] Detect common project types from files in the current directory.
- [ ] Summarize project metadata without modifying files.
- [ ] Add explicit tests for project detection.

## 0.3.x — Safe project utilities

- [ ] Add a dry-run-first cleanup command for known generated directories.
- [ ] Require explicit confirmation before destructive operations.
- [ ] Add configurable project templates.

## Longer term

- [ ] Package and distribute binaries for supported platforms.
- [ ] Document stable command and output contracts.
- [ ] Build a contributor community around practical developer workflows.
