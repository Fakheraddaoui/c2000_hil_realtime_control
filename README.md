# ⏱️ Deterministic Real-Time Control for HIL Simulation (TI C2000)

Real-time control module for an EV HIL bench, in the role of a dSPACE
MicroAutoBox: **CPU1+CLA1** run 1 kHz low-level loops (steering, motor,
pedals), **CPU2+CLA2** run path tracking (Pure Pursuit, Stanley, LQR, MPC),
talking to NI VeriStand / dSPACE over CAN & Ethernet and to a companion
ROS 2 PC for SIL.

## Layout
```
firmware/src/    stanley (front-axle law) · lqr (state feedback + SIL plant)
                 pedal_map (deadband + brake priority) · cycle_monitor (WCET/overruns)
firmware/test/   Unity suite incl. 7 documented test cases (test_cases.c)
scripts/         HIL scenario automation (Python)
```
The algorithm sources are portable C99: the same files compile in Code
Composer Studio for the TMS320F28379D and on the host for unit testing —
CLA offload is a build-time placement decision, not a code change.

## Run the tests
```bash
make -C firmware test
python3 scripts/run_hil_scenarios.py
```
> Firmware unit tests run with a vendored Unity harness (`make test`) — no
> Ruby/Ceedling required.

See [docs/TEST_CASES.md](docs/TEST_CASES.md) for seven documented test cases with concrete inputs, expected values, and measured results.
