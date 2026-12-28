<div align="center">

# CapsSwitch

**macOS-style language switching for Windows.**

![Language](https://img.shields.io/badge/C-C17-00599C)
![Platform](https://img.shields.io/badge/Windows-x64-0078D4)
![API](https://img.shields.io/badge/API-Win32-555555)
![Status](https://img.shields.io/badge/status-development-orange)

One key. Two actions. No unnecessary complexity.

</div>

## How it works

| Action | Result |
| --- | --- |
| Tap Caps Lock | Switch input language |
| Hold Caps Lock (350 ms by default) | Toggle Caps Lock |
| Keep holding | No repeated toggles |

## Design goals

- Native C17 and Win32, without external runtime dependencies.
- Visible system tray icon with enable/disable and exit controls.
- Portable INI configuration and optional Windows startup.
- No services, drivers, telemetry, or keyboard input history.
- Reliability first, responsiveness second, simplicity third.

## Build from source

Requirements: Windows 11 x64, Microsoft Visual Studio Build Tools with MSVC x64/x86 and Windows SDK, and Windows PowerShell 5.1 or later.

Once the initial source files are committed, run:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
```

Launch `CapsSwitch.exe` normally, or use `-verbose` for diagnostic logging.

## Configuration

The initial implementation is intended to create `CapsSwitch.ini` beside the executable:

```ini
[General]
HoldDuration=350
Enabled=1
```

Hold duration is expressed in milliseconds (1–1000). Startup registration is managed separately through the current user's Windows Run key.

## Development status

**Pre-release / 0.1.** Windows runtime behavior, elevated applications, fast typing, sleep/resume and game compatibility require testing. No stable release is available yet. Disable or exit the utility if a game or anti-cheat system objects to keyboard hooks.

See [Design](DESIGN.md) and [Testing](TESTING.md) for the development plan.

## License

Not yet selected. No open-source license is granted at this stage.
