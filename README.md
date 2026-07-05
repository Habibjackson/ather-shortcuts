# ather-shortcuts

`ather-shortcuts` owns platform shortcut contracts, registration, conflict
detection, and dispatch for Ather.

The repository defines shortcut identity and policy independently from Runtime,
Shell, Window, Application Manager, and transport. Platform-specific keyboard
capture is represented by an abstract backend interface.

## What This Repository Owns

- Shortcut identifiers and definitions.
- Shortcut context model.
- Registration and unregistration.
- Conflict detection.
- Shortcut lookup and dispatch.
- Default platform shortcuts.
- Backend abstraction for future Wayland, X11, Windows, macOS, and test
  backends.

## What This Repository Does Not Own

- Runtime lifecycle or orchestration.
- Shell UI or overlay behavior.
- Window focus or application focus policy.
- IPC contracts or transport.
- Keyboard protocol implementation.
- Application launching or business behavior.

## Default Shortcuts

- `Super`: open Launcher.
- `Alt+Tab`: next window.
- `Alt+Shift+Tab`: previous window.
- `Ctrl+Alt+T`: launch Terminal.
- `Super+S`: open Settings.
- `Super+N`: open Notification Center.
- `Super+Q`: open Quick Settings.
- `Esc`: close active overlay.

## Current Status

Sprint 2 implemented the core shortcut service, default shortcuts, backend
interface, Runtime integration, IPC contracts, IPC Local transport support, and
Shell intent routing.

## Build And Test

This repository currently uses manual CMake commands:

```sh
cmake -S . -B build -DATHER_SHORTCUTS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Public API

Public headers live under `include/Ather/Shortcuts/`.

Consumers should use `ShortcutService` and `IShortcutBackend`. Backend-specific
keyboard objects must not appear in the public API.

## Key Documents

- [ShortcutArchitecture.md](docs/ShortcutArchitecture.md)
- [ShortcutAPI.md](docs/ShortcutAPI.md)
- [BackendArchitecture.md](docs/BackendArchitecture.md)
- [DogfoodingReport.md](docs/DogfoodingReport.md)
- [ValidationReport.md](docs/ValidationReport.md)
