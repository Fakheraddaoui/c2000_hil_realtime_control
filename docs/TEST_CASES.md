# Test Cases — Deterministic HIL Control (C2000)

Executable source: `firmware/test/test_cases.c` (runs in CI via `make -C firmware test`).
"Actual" values are measured outputs from running the real functions on the host.

| # | Function under test | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| TC-1 | `stanley_step()` | cte=1 m, v=10 m/s, k=2.5, heading err 0 | atan(2.5/10.1) = **0.24265 rad** | 0.24265 rad | ✅ PASS |
| TC-2 | `stanley_step()` clamp | 0.5 rad heading err + 5 m cte at 2 m/s | saturates at **±0.6 rad**; zero error → exactly 0 | +0.6 / −0.6 / 0.0 | ✅ PASS |
| TC-3 | `lqr_step()` | x=[2, 0], K=[4.0, 2.8], u∈[−5, 5] | raw −8 **clamped to −5**; x=[0.5, 0] → −2.0 (linear) | −5.0000 · −2.0000 | ✅ PASS |
| TC-4 | LQR closed loop (SIL) | 2 m initial error, double-integrator plant, 1 kHz × 3 s | converges, \|e\| < 0.05 m (ζ=0.7, ωn=2) | e = −0.042 m after 3 s | ✅ PASS |
| TC-5 | `pedal_to_torque()` | 4 % / 52.5 % / 100 % gas, 5 % deadband, 300 Nm max | **0** (deadband) / **150 Nm** / **300 Nm** | 0.000 / 150.000 / 300.000 | ✅ PASS |
| TC-6 | `pedal_to_torque()` priority | gas 80 % AND brake 50 % pressed | brake wins: **−568.42 Nm** ((50−5)/95 × 1200) | −568.421 Nm | ✅ PASS |
| TC-7 | `cyc_report()` (1 kHz ISR monitor) | 999 × 620 µs + one 850 µs spike, 800 µs budget | WCET **850 µs**, **1 overrun**, avg 620 µs over 1000 cycles | 850 / 1 / 620 / 1000 | ✅ PASS |

Suite result: **7/7 passed**.
