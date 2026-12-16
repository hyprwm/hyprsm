## hyprsm

A simple system monitor for Wayland compositors written in hyprtoolkit

## Usage

```sh
hyprsm
```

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
