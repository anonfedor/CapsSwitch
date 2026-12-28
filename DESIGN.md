# Design principles

Reliability > responsiveness > simplicity > size.

- Pure C17, native Win32, x64; no external runtime dependencies.
- WH_KEYBOARD_LL; suppress only unmodified Caps Lock, ignore autorepeat, pass unrelated keys through. Tag synthetic input and avoid recursion.
- Tap on release switches layout; long press toggles Caps Lock once at threshold. Default 350 ms, configurable 1–1000 ms, uint16_t after validation.
- Initial implementation uses SendInput / Win+Space; no automatic fallback. Test focus changes, privilege boundaries and overlapping keystrokes.
- Event-driven message loop; no polling. Keep disk I/O outside hook callback.
- Always provide a tray icon, enable/disable (unhook), exit, and restore icon after Explorer restart.
- Create INI beside executable on first run; preserve user settings. Optional HKCU Run registration, off by default.
- Verbose diagnostics must not record ordinary keystrokes or text.
- No services, drivers, telemetry, anti-cheat bypass or automatic text correction.
- Windows may silently remove a timed-out hook; do not claim perfect health detection.
