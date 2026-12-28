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

Run:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
```

Launch `CapsSwitch.exe` normally, or use `-verbose` for diagnostic logging.

## Configuration

CapsSwitch creates `CapsSwitch.ini` beside the executable. Use Settings in the tray to change values, or edit the INI manually and select Reload settings.

```ini
[General]
HoldDuration=350
Enabled=1
Verbose=0
```

Hold duration is expressed in milliseconds (1–1000). Startup registration is managed separately through the current user's Windows Run key.

## Development status

**Pre-release / 0.3-dev.3.** Windows runtime behavior, elevated applications, fast typing, sleep/resume and game compatibility require testing. No stable release is available yet. Disable or exit the utility if a game or anti-cheat system objects to keyboard hooks.

## Privileges and startup

Normal EXE launch and ordinary HKCU Run startup remain supported. Windows privilege isolation can prevent switching in administrator applications when CapsSwitch runs without elevation. An explicitly elevated CapsSwitch worked in both ordinary and elevated windows during field tests of 0.2.2-dev.1. The UAC secure desktop is not supported.

For optional elevated logon startup, the administrator can manually configure an interactive Task Scheduler task with highest available privileges for their own account. Use a protected installation directory such as Program Files, including protected executable, INI, log and parent directories; never schedule an elevated executable from a user-writable directory. Disable the ordinary startup entry first. CapsSwitch does not install or manage tasks itself. Review and test 0.3 before using unattended elevated startup.

Settings does not launch external editors or shells. Apply writes the three known General keys, replacing that section (other sections remain untouched). Apply closes the dialog; Cancel and Defaults alone do not save changes. The command-line -verbose enables temporary logging without changing the saved preference. Duration-only Apply preserves that override; explicitly changing logging, applying Defaults, or Reload settings clears it.

See [Design](DESIGN.md) and [Testing](TESTING.md) for the development plan.

## License

Not yet selected. No open-source license is granted at this stage.
