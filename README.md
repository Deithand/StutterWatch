# StutterWatch

StutterWatch is a Windows-first tool for monitoring frame pacing and micro stutters in games without injecting into the game process. Metrics are gathered externally via [PresentMon](https://github.com/GameTechDev/PresentMon) or ETW (future work).

## Features

- Launches PresentMon as a subprocess and parses its stdout to obtain frame times.
- Calculates FPS, 1%/0.1% low, 95/99 percentiles and spike counts.
- Optional transparent overlay HUD rendered with Dear ImGui.
- Records session to CSV and generates a minimal HTML report with inline graphs.

## Building

Project uses **CMake** and expects dependencies via `FetchContent` (Dear ImGui, spdlog).

```
cmake -S . -B build
cmake --build build
```

On Windows you may use [vcpkg](https://github.com/microsoft/vcpkg) for additional dependencies.

## Usage

Basic command line:

```
stutterwatch --target "Game Window Title" --record out.csv --overlay
```

Arguments:

- `--target <title|pid>`: Window title substring or PID to monitor.
- `--record <path>`: Write CSV log and produce `<path>.html` report.
- `--overlay`: Display HUD overlay (Windows only).
- `--threshold-ms <ms>`: Spike threshold (default 25ms).

Ensure [`presentmon.exe`](https://github.com/GameTechDev/PresentMon) is available in the working directory or specify its path when creating `PresentMonSource`.

## Limitations

- Overlay currently supports only windowed/borderless modes.
- For safety with anti-cheat systems, no DLL injection is used. Fullscreen exclusive may disable the overlay.
- On non-Windows platforms the tool compiles but runs in a dummy mode generating synthetic data.

## License

MIT License. See [LICENSE](LICENSE) for details.
