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

**Pre-release / 0.3-dev.3 — feature freeze and daily-use testing (2026-12-28).** The maintainer reports successful Windows build, settings and tray operation, and elevated scheduled startup after reboot. Long-term reliability, remaining regression cases and game compatibility are not certified. No stable release is declared. Disable or exit the utility if a game or anti-cheat system objects to keyboard hooks.

## Privileges and startup

Normal EXE launch and ordinary HKCU Run startup remain supported. Windows privilege isolation can prevent switching in administrator applications when CapsSwitch runs without elevation. An explicitly elevated CapsSwitch worked in both ordinary and elevated windows during field tests of 0.2.2-dev.1. The UAC secure desktop is not supported.

For optional elevated logon startup, the administrator can manually configure an interactive Task Scheduler task with highest available privileges for their own account. Use a protected installation directory such as Program Files, including protected executable, INI, log and parent directories; never schedule an elevated executable from a user-writable directory. Disable the ordinary startup entry first. CapsSwitch does not install or manage tasks itself. Review and test before using unattended elevated startup. The maintainer's Windows 11 installation has passed the initial reboot test; this is not a general security certification.

Settings does not launch external editors or shells. Apply writes the three known General keys, replacing that section (other sections remain untouched). Apply closes the dialog; Cancel and Defaults alone do not save changes. The command-line -verbose enables temporary logging without changing the saved preference. Duration-only Apply preserves that override; explicitly changing logging, applying Defaults, or Reload settings clears it.

### Optional elevated startup (Windows PowerShell 5.1)

Build and test first. Exit CapsSwitch, then open PowerShell elevated under the same split-token administrator account that will use the utility. Copy the tested EXE and, optionally, its INI into a fresh administrator-protected directory under Program Files. Keep standard ACLs; do not grant ordinary users write/delete access to the elevated executable, data, or containing directories. Do not copy an old diagnostic log. Disable/remove the ordinary HKCU Run entry before scheduling:

```powershell
$ErrorActionPreference = 'Stop'
$dest = Join-Path $env:ProgramFiles 'CapsSwitch'
$exe = Join-Path $dest 'CapsSwitch.exe'
if (!(Test-Path -LiteralPath $exe -PathType Leaf)) {
    throw "CapsSwitch.exe not found: $exe"
}
$user = [System.Security.Principal.WindowsIdentity]::GetCurrent().Name
Remove-ItemProperty -Path 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Run' -Name CapsSwitch -ErrorAction SilentlyContinue
$action = New-ScheduledTaskAction -Execute $exe -WorkingDirectory $dest
$trigger = New-ScheduledTaskTrigger -AtLogOn -User $user
$principal = New-ScheduledTaskPrincipal -UserId $user -LogonType Interactive -RunLevel Highest
$settings = New-ScheduledTaskSettingsSet -ExecutionTimeLimit ([TimeSpan]::Zero) -MultipleInstances IgnoreNew -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries
Register-ScheduledTask -TaskName 'CapsSwitch' -Description 'macOS-style Caps Lock language switching' -Action $action -Trigger $trigger -Principal $principal -Settings $settings
Start-ScheduledTask -TaskName 'CapsSwitch'
```

Check the process path, task state and execution time limit:

```powershell
Get-Process CapsSwitch | Select-Object Id, Path
Get-ScheduledTask -TaskName CapsSwitch | Select-Object TaskName, State
(Get-ScheduledTask -TaskName CapsSwitch).Settings.ExecutionTimeLimit
```

Expect the protected EXE path, Running (once the process is started), and PT0S (no execution time limit). Reboot and test ordinary and elevated windows. No password is stored by this interactive task. Do not enable the tray's ordinary startup option while using the scheduled task. To remove the task, exit CapsSwitch and run `Unregister-ScheduledTask -TaskName CapsSwitch -Confirm:$false` in elevated PowerShell. No automatic task registration or privilege escalation is implemented.

See [Design](DESIGN.md) and [Testing](TESTING.md) for the development plan.

## License

Not yet selected. No open-source license is granted at this stage.
