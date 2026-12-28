# Windows test checklist

No runtime tests have been confirmed yet.

- [ ] Build with MSVC x64 and Windows PowerShell 5.1
- [ ] Short tap switches layout once
- [ ] Long press toggles Caps Lock on and off, LED follows
- [ ] Five-second hold does not repeat
- [ ] Short tap preserves existing Caps Lock state
- [ ] Modified Caps Lock passes through normally
- [ ] Rapid typing and overlapping keys
- [ ] Focus changes, elevated windows and terminals
- [ ] INI creation, invalid values and reload
- [ ] Tray disable, enable and exit
- [ ] Explorer restart, sleep/resume, lock/unlock
- [ ] Single-instance behavior
- [ ] Optional startup registration/removal
- [ ] Verbose log contains no ordinary keyboard input
- [ ] Game compatibility (no anti-cheat bypass)

## 0.2.1 regression tests (pending)

- [ ] Startup registration: executable paths of 258 and 259+ UTF-16 code units; opening tray menu must not crash, over-limit registration must be rejected.
- [ ] Explorer unavailable at launch: hook remains inactive until tray registration succeeds.
- [ ] Explorer restart and primary display DPI change: existing icon recovery via NIM_MODIFY, no endless retry.
- [ ] Desktop-switch diagnostics distinct from focus/modifier cancellation.
- [ ] Hold Caps while switching to an elevated window, release there, return to normal window; verify first subsequent Caps tap. Repeat with UAC and lock/unlock. Missing key-up recovery is not guaranteed.
- [ ] Repeat normal tap/hold, long hold, modifiers, INI reload, verbose log and exit tests.
