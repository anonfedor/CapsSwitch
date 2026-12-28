# 0.1 review and field testing

The initial implementation must remain unchanged until the first real-world test. Track the full review in [issue #1](https://github.com/anonfedor/CapsSwitch/issues/1).

In particular, when rearming the long-press timer fails after Caps key-down has been swallowed, enter CANCELLED, consume the corresponding key-up and log the error. Never transition to PASS for this case.

Test UAC and elevated windows, session lock/unlock, and both Windows Caps Lock deactivation modes. The Shift deactivation case has a defined goal but no agreed implementation yet. Do not change global keyboard settings.

Keep the existing input ordering until observed behavior justifies a change. Record actual test results before making fixes.
