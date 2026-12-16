## hyprsm

A simple system monitor for Wayland compositors written in hyprtoolkit

## Usage

```sh
hyprsm
```

- Processes: apps, and the processes in the background, with their user, CPU, memory, disk and GPU use
  - Apps are what's connected to the display, with what they started. It works with any compositor, and with Xwayland
  - Background processes are grouped by name, kernel threads can be shown from the `⋯` menu
  - Apps have their icons, from their desktop entries or the icon theme
  - Search by name or PID, click a column to sort by it, a group to expand it, or a process to see everything about it: its memory, threads, priority, I/O and more
  - Right click to end, kill, suspend or resume, change the priority, copy the command line, or open where it is
  - Disk and GPU use are only known of your own processes
- Utilization: the CPU, memory, swap, GPUs, disks, network interfaces and batteries, with a minute of history on a grid
  - Details like the CPU's speed, caches and temperature, what the memory is used for, how full the disks are, or the network's addresses
  - How much the system stalled waiting for the CPU, memory and disks
  - GPUs are AMD's for now, virtual network interfaces can be shown from the `⋯` menu

How often it updates is in the `⋯` menu. What's picked and how things are sorted is remembered.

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
