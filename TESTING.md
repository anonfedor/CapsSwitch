# Windows test checklist

Runtime tests were confirmed for 0.1; see CHANGELOG.md. Later versions have separate test results.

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

## 0.2.2-dev.1 — UAC diagnostic experiment

Based on 0.2.1, with verbose-only numeric tracing. No intentional change to gesture decisions, injection privileges, or reload behavior. Do not run elevated or disable UAC for this test.

1. Exit the old instance, build and launch with `-verbose` in a separate directory.
2. Verify Caps taps and holds in an ordinary window.
3. Launch an application as administrator and accept UAC. Test Caps in the elevated window, then in an ordinary window.
4. If switching fails, test several taps in the ordinary window, then use Reload settings and test again. Preserve the full log.
5. Repeat with UAC cancelled and with Caps held across the desktop transition.

TRACE state is the state at enqueue time; hook_handle=1 indicates a non-null stored handle, not proof the hook is active. Physical Caps events include the Windows event tick count. SendInput detail packs requested count in the high byte and sent count in the low byte (e.g. 1028 = 4/4; 1024 = 4/0). Log timestamps reflect message processing, not exact event arrival. Trace delivery is best effort; absence of a record is not proof of absence of an event. No ordinary keystrokes, window titles, or process names are collected. Additional tracing can perturb timing.

Known 0.2.1 issue: intermittent persistent loss of switching following UAC acceptance/elevated-window focus, reportedly recovered by Reload settings. Cause unconfirmed. This diagnostic branch is not a fix.
