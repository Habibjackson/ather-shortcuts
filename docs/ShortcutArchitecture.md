# Shortcut Architecture

`ather-shortcuts` is the domain service for global shortcuts.

It owns shortcut definitions, registration, conflict detection, active shortcut
enumeration, and dispatch. Runtime owns service lifetime and maps triggered
shortcut ids to platform actions.

The Shell never owns shortcut policy. It may capture key sequences until a
platform backend is available, then forward them to Runtime as user intent.
