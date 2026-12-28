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
