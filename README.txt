CapsSwitch 0.3-dev.3 - Windows x64, C17, Win32

Build in Windows PowerShell 5.1:
  powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
  .\CapsSwitch.exe -verbose

Requires MSVC x64/x86 and Windows SDK. No administrator required.
Exit existing instance from tray before rebuilding or starting with -verbose.
The build script uses cmd internally only to initialize the MSVC environment.

Short Caps: Win+Space on release. Long Caps: native Caps toggle at threshold.
Modified Caps passes through if modifiers already held at key down.
If focus changes or modifiers are held at decision time, gesture is cancelled.
Auto-repeat suppressed for intercepted gestures. Other keys not suppressed.
INI created beside EXE on first launch. Settings applies and saves known General keys; Reload settings rereads manual edits. No external editor is launched.
HoldDuration: 1..1000 ms, default 350; Windows timers have coarse resolution.
Enabled: 0 or 1. Tray double-click toggles. Exit removes hook.
Startup registration is opt-in via HKCU Run; menu shows registration only,
not Task Manager Startup Apps approval/disable status. Disable before moving EXE.
Do not enable ordinary startup when using elevated Task Scheduler startup.
See README.md for setup and removal.
Verbose=0 or 1 controls persistent logging; -verbose enables temporary logging without changing the INI. Duration-only Apply preserves the temporary override; explicit logging changes, applied Defaults or Reload settings clear it. Verbose writes CapsSwitch.log beside EXE, append-only, no ordinary key contents.
Logs record insertion of shortcut, not confirmation of layout change.

Status: feature freeze, daily-use testing since 2026-12-28. Maintainer reports successful Windows build and elevated startup after reboot. Author environment has not independently run Windows tests.
Normal mode may not work with elevated apps. Explicit elevated launch is optional; secure UAC desktop remains unsupported. See README.md for protected-directory and optional interactive scheduled startup requirements. Test before configuring elevated unattended startup.
Rapid typing before Caps release may use old layout. Windows timer/message
scheduling can affect threshold. Hook can be silently removed by Windows.
Multiple physical keyboards pressing Caps simultaneously not distinguished.
Verbose disk writes run in window message loop, not in hook itself, but may
still delay the same thread if disk stalls. No log rotation in 0.1.
Exit before games if desired; no anti-cheat compatibility guarantees.

First tests: Notepad with two layouts; short/long, long hold/repeat, short when
Caps enabled, Shift+Caps, fast typing, changing threshold, sleep/resume,
tray disable/enable and exit, Explorer restart, elevated apps separately.
