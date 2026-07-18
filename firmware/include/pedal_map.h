#ifndef PEDAL_MAP_H
#define PEDAL_MAP_H
/* Gas/brake pedal (0..100 %) to signed torque command [-max_brake, +max_drive]
 * with a deadband so a resting foot commands exactly zero. */
typedef struct {
    float deadband_pct;    /* below this: 0 torque */
    float max_drive_nm;
    float max_brake_nm;
} pedal_map_t;

void  pedal_init(pedal_map_t *p, float deadband_pct, float max_drive_nm, float max_brake_nm);
/* One pedal at a time; brake wins if both pressed. Returns torque in Nm. */
float pedal_to_torque(const pedal_map_t *p, float gas_pct, float brake_pct);
#endif
