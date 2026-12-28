CapsSwitch 0.1 - Windows x64, C17, Win32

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
INI created beside EXE on first launch; edit via tray, then Reload settings.
HoldDuration: 1..1000 ms, default 350; Windows timers have coarse resolution.
Enabled: 0 or 1. Tray double-click toggles. Exit removes hook.
Startup registration is opt-in via HKCU Run; menu shows registration only,
not Task Manager Startup Apps approval/disable status. Disable before moving EXE.
Verbose writes CapsSwitch.log beside EXE, append-only, no ordinary key contents.
Logs record insertion of shortcut, not confirmation of layout change.

Known limitations: source not compiled or run on Windows in author environment.
SendInput may fail with elevated apps; no automatic elevation or fallback.
Rapid typing before Caps release may use old layout. Windows timer/message
scheduling can affect threshold. Hook can be silently removed by Windows.
Multiple physical keyboards pressing Caps simultaneously not distinguished.
Verbose disk writes run in window message loop, not in hook itself, but may
still delay the same thread if disk stalls. No log rotation in 0.1.
Exit before games if desired; no anti-cheat compatibility guarantees.

First tests: Notepad with two layouts; short/long, long hold/repeat, short when
Caps enabled, Shift+Caps, fast typing, changing threshold, sleep/resume,
tray disable/enable and exit, Explorer restart, elevated apps separately.
