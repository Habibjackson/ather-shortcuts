# Ather Shortcuts

`ather-shortcuts` owns platform shortcut contracts, registration, conflict
detection, and dispatch. It is independent of Runtime, Shell, Window,
Application Manager, and transport.

The repository exposes a backend interface for platform-specific keyboard
capture, but no backend-specific objects appear in the public API.
