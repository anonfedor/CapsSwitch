# Changelog

## 0.3-dev.3 — temporary logging override

- Separate persistent Verbose preference, temporary -verbose override, and effective logging.
- Duration-only Apply preserves temporary logging without persisting it.
- Explicit logging changes, Defaults applied, or Reload settings clear the temporary override.
- 2026-12-28: maintainer reports successful build, tray/checkbox cross-toggle, normal operation and elevated scheduled startup after reboot. Feature freeze; daily-use testing begins. Full regression/security certification not claimed.
- Deferred UI feedback: clarify ordinary startup label and prevent duplicate startup registration when a scheduled task is configured.

## 0.3-dev.2 — exact duration input

- Add numeric duration entry synchronized with the slider.
- Validate 1–1000 ms before applying settings.
- Restore shellapi.h alongside commctrl.h (build fix from dev.1).
- Windows build and runtime testing pending.

## 0.3-dev.1 — settings experiment

- Native Win32 settings dialog with trackbar, enabled and logging checkboxes, Defaults, Cancel and Apply.
- Keep INI/log beside EXE; add Verbose key and startup-only -verbose override.
- Remove external editor launch; keep Reload settings and normal HKCU Run support.
- Preserve 0.2.1 keyboard algorithm. Diagnostic 0.2.2-dev.1 branch retained separately; field testing indicated privilege-dependent behavior, not a confirmed stuck state.
- Optional elevated startup is externally managed and requires a protected directory; no automatic elevation or task creation.
- Build and runtime verification pending.

## 0.2.1 — development / testing pending

- Check executable path length before formatting HKCU Run command; reject paths exceeding 258 UTF-16 code units without crashing.
- Recover existing tray icon via NIM_MODIFY if NIM_ADD fails.
- Give desktop-switch events a distinct diagnostic message.
- Preserve tray-first startup policy and existing keyboard gesture logic.
- Add regression tests for missing key-up during elevated-window transitions; no speculative timeout recovery.

## 0.2 — development / testing pending

- Rearm early long-press timer for remaining duration; cancel and log on rearm failure.
- Reset gesture on WTS session and desktop-switch notifications (coverage requires testing).
- Retry tray registration if Explorer is not ready.
- Reduce startup and editor stack buffers; load small tray icons.
- Warn once if verbose log cannot be opened.
- Preserve existing language switching and input ordering.
- Shift-based Caps Lock deactivation remains unresolved.

## 0.1 — field-tested baseline

- Native Caps Lock tap/hold switching, tray, INI, startup registration and verbose logging.
- Correct MSVC build by compiling C separately and linking resources.
- User confirmed build, tap/hold, Shift+Caps passthrough, five-second hold, INI reload, logging and operation with and without UAC. Exact UAC sequence and latency not established.
- Preserved at branch `baseline/0.1`.
