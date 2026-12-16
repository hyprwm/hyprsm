## hyprsm

A simple system monitor for Wayland compositors written in hyprtoolkit

## Usage

```sh
hyprsm
```

- Processes: apps, and the processes in the background, with their user, CPU and memory
  - Apps are what's connected to the display, with what they started. It works with any compositor, and with Xwayland
  - Background processes are grouped by name, kernel threads can be shown from the `⋯` menu
  - Click a column to sort by it, click a group to expand it, right click to end or kill
- Utilization: the CPU, memory and swap, with a minute of history, and details like the CPU's speed and caches, or what the memory is used for

See `--help` for more.

## Build

```sh
cmake -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE:STRING=Release -S . -B build
cmake --build build -j$(nproc)
```

Dependencies:
- hyprtoolkit
- hyprutils

## Translations

Translations live in `src/i18n/Engine.cpp`. Anything missing falls back to English.
