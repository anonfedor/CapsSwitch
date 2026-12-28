# Windows test checklist

0.1 baseline and selected 0.2.1/0.2.2-dev.1 tests have been reported. Remaining regression checks are pending.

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

## 0.3-dev.1 settings

- [ ] MSVC build and launch; verify Settings opens, slider and label follow each other, keyboard navigation and DPI scaling.
- [ ] Defaults and Cancel/close do not save; Apply saves and closes. Test 1, 350, 1000 ms, existing INI without Verbose, and read-only INI/directory.
- [ ] Toggle logging on/off without restart; -verbose enables on launch and reload can disable it. Ordinary keystrokes are not logged.
- [ ] Verify Enabled state, tray toggle, reload, ordinary startup, exit and previous tap/hold tests.
- [ ] Review privileged GUI and protected file access before scheduling unattended elevation. Manually test elevated mode, ordinary/elevated windows and UAC return.
- [ ] After review, test administrator-authorized interactive logon task from protected installation path; ordinary Run registration disabled, only one instance, tray visible, no external editor, exit works.

## 0.3-dev.3 logging regression

- [ ] With Verbose=0, start with -verbose. Settings checkbox must remain unchecked and indicate temporary logging. Change only duration and Apply: INI remains 0 and log continues.
- [ ] Explicitly toggle logging and Apply: saved value matches checkbox and temporary override is cleared. Cancel does not change either state.
- [ ] Defaults followed by Apply, or Reload settings with Verbose=0, disables temporary logging. Relaunch without -verbose must not inherit temporary logging.

## Field report — 2026-12-28 (0.3-dev.3)

Maintainer-reported results for source snapshot 533bff27376c38179cd48bc5087199b92f9fa0f9:

- [x] Windows build and ordinary use; no further bugs reported in initial testing.
- [x] Tray double-click toggles on/off; enabling with double-click and disabling via checkbox, and the reverse, work consistently.
- [x] Interactive elevated scheduled task starts EXE from Program Files; task state Running observed. Existing desktop instance initially prevented a second instance, as expected.
- [x] After reboot, startup and language switching in ordinary and elevated windows work normally.
- [ ] Independently verify all individual logging, settings, DPI, sleep and other regression cases above; blanket positive report is not evidence of each exact edge case.
- [ ] Extended daily-use testing, including >72 hours if practical. ExecutionTimeLimit was configured to zero; actual PT0S output not yet reported.

Feature freeze: no source changes until a real defect or explicit resumption. Remaining UI feedback: replace misleading '(registered)' wording on ordinary startup menu and avoid enabling HKCU Run when scheduled startup is configured. Future task detection must distinguish the correct executable/account/task and be tested; do not implement during freeze.
