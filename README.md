## hyprsm

A simple system monitor for Wayland compositors written in hyprtoolkit

## Usage

```sh
hyprsm
```

- Processes: every process, with its user, CPU and memory. Click a column to sort by it, right click a process to end or kill it
- Utilization: how busy the CPU and each core are, and how full the memory and swap are, over the last minute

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
