#include "pedal_map.h"

static float clampf(float v, float lo, float hi)
{ return v < lo ? lo : (v > hi ? hi : v); }

void pedal_init(pedal_map_t *p, float deadband_pct, float max_drive_nm, float max_brake_nm)
{
    p->deadband_pct = deadband_pct;
    p->max_drive_nm = max_drive_nm;
    p->max_brake_nm = max_brake_nm;
}

static float scale(float pct, float deadband, float max_out)
{
    pct = clampf(pct, 0.0f, 100.0f);
    if (pct <= deadband) return 0.0f;
    return (pct - deadband) / (100.0f - deadband) * max_out;
}

float pedal_to_torque(const pedal_map_t *p, float gas_pct, float brake_pct)
{
    const float brake = scale(brake_pct, p->deadband_pct, p->max_brake_nm);
    if (brake > 0.0f) return -brake;               /* brake overrides gas */
    return scale(gas_pct, p->deadband_pct, p->max_drive_nm);
}
