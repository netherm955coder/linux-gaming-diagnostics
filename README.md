# Linux Gaming Diagnostics

Early development build of a native Qt Quick application for Linux and Wayland.

## Current capabilities

Scan installed gaming tools, count Steam compatibility prefixes, detect Proton installs and a common 32-bit Vulkan loader, inspect Proton or Wine log lines with a few failure hints, and export a report with home paths redacted.

## Requirements

Optional Steam, Wine, Vulkan tools and graphics utilities. Build dependencies: CMake, C++17, Qt 6 Core, Gui, Network, Qml, Quick, QuickControls2, DBus and Test, plus qt6-svg for the icon.

## Build and run

```sh
bin/test
./build/linux-gaming-diagnostics
cmake --install build --prefix "$HOME/.local"
```

Uninstall the local install by removing only paths listed in `build/install_manifest.txt` after reviewing them. The application can run from its build directory without installation.

## Keyboard

Ctrl+R refreshes; Ctrl+Q quits. Tab and Shift+Tab navigate controls.

## Troubleshooting

If the window does not open, check that Qt 6 Quick and a Wayland compositor are installed. Run `QT_QPA_PLATFORM=offscreen bin/test` to test without a display. The status line shows backend errors. For Omarchy actions, run `omarchy plugin --help`; for Ollama, check `ollama list`; for gaming, check the relevant tool directly.

## Current limits

32-bit dependency analysis, driver mismatch checks, DXVK/VKD3D checks, game-specific recommendations, shader analysis and reversible fixes are pending.

## Security

Diagnostics are read-only. Log export replaces the home path and /home user names, but users should inspect reports before sharing.

## Development

See [Research](docs/RESEARCH.md), [Architecture](docs/ARCHITECTURE.md), [Roadmap](ROADMAP.md), [Progress](PROGRESS.md), [Bugs](BUGS.md), [Contributing](CONTRIBUTING.md) and [Security policy](SECURITY.md). License: MIT; Omarchy scaffold attribution is in LICENSE.
