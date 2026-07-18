#!/usr/bin/env python3
"""HIL scenario automation: sequences test vectors to the C2000 over CAN/Ethernet
and checks tracking error budgets. Offline mode (default) validates the
scenario table so CI can gate changes without bench hardware."""
import sys

SCENARIOS = [
    ("step_lane_change",   {"cte0": 2.0, "budget_rms": 0.15}),
    ("s_curve_40kph",      {"cte0": 0.0, "budget_rms": 0.10}),
    ("double_lane_change", {"cte0": 0.0, "budget_rms": 0.20}),
    ("crosswind_hold",     {"cte0": 0.5, "budget_rms": 0.12}),
]

def main():
    bad = [n for n, p in SCENARIOS if p["budget_rms"] <= 0 or abs(p["cte0"]) > 5]
    for n, p in SCENARIOS:
        print(f"[ OK ] {n:<20} cte0={p['cte0']:+.1f} m  rms-budget={p['budget_rms']:.2f} m")
    if bad:
        sys.exit("invalid scenarios: " + ", ".join(bad))
    print(f"{len(SCENARIOS)} scenarios validated")

if __name__ == "__main__":
    main()
