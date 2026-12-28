# Changelog

## 0.2.2-dev.1 — diagnostic experiment

- Add verbose-only tracing of physical Caps events, gesture state, decisions, SendInput counts, desktop/session transitions, tray menu and reload.
- No intended behavioral fix for UAC recovery; Windows build and runtime testing pending.
- Keep normal keyboard input and window titles out of logs.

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
