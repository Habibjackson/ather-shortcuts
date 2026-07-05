# Dogfooding Report

Sprint 2 dogfooding validates the default desktop shortcuts:

- `Super` opens the Launcher.
- `Alt+Tab` opens or advances the Task Switcher.
- `Alt+Shift+Tab` moves backward in the Task Switcher.
- `Ctrl+Alt+T` launches Terminal.
- `Super+S` opens Settings.
- `Super+N` opens Notification Center.
- `Super+Q` opens Quick Settings.
- `Esc` closes the active overlay.

The Shell forwards observed shortcuts to Runtime. Runtime dispatches through
`ShortcutService` and returns typed shortcut trigger events over IPC.
