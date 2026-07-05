# Backend Architecture

`IShortcutBackend` is the adapter boundary for platform-specific shortcut
capture.

Initial Runtime integration may dispatch Shell-observed key sequences through
IPC. Future backends can support Wayland, X11, Windows, or macOS without
changing the `ShortcutService` public API.
