# Safety and testing checklist

This project is intentionally staged. Do not treat a successful APK build as proof that the app is a finished or fully tested VR game.

## Before installing

- Confirm the build came from your own GitHub repository.
- Confirm the artifact is named `GorillaVR-debug-apk` and the workflow completed successfully.
- Keep the headset software updated. Meta's OpenXR guidance warns that the Khronos Android loader integration requires Quest OS v62 or later.
- Use a normal, clear Guardian play area and take breaks.

## Stage 0 expected behavior

Stage 0 only initializes and destroys an OpenXR instance. It does not create a session or render frames. A black/empty immersive view is not a gameplay milestone. Check Android logs for `OpenXR instance created successfully` when diagnosing the smoke test.

## Stability rules for future stages

- Start with one eye-buffer size recommended by the runtime; do not hardcode oversized swapchains.
- Handle `XR_SESSION_STATE_STOPPING`, `EXITING`, and `LOSS_PENDING` correctly.
- Never render or access swapchain images outside a valid acquired/waited image lifecycle.
- Use bounded allocations; avoid per-frame heap allocations.
- Clamp locomotion velocity and acceleration; provide a stationary comfort option.
- Pause simulation when the app loses focus and resume only after the runtime state allows it.
- Test each change on-device before adding another subsystem.
- Stop testing if the headset becomes unusually hot, performance becomes unstable, or the user feels discomfort.

No software can guarantee zero crashes. The goal is to reduce risk with small changes, error checks, and real-device tests.
