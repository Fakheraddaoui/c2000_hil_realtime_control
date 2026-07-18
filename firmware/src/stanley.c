#include "stanley.h"
#include <math.h>

static float clampf(float v, float lo, float hi)
{ return v < lo ? lo : (v > hi ? hi : v); }

void stanley_init(stanley_t *s, float k, float max_steer_rad, float softening)
{
    s->k = k;
    s->max_steer_rad = max_steer_rad;
    s->softening = softening;
}

float stanley_step(const stanley_t *s, float heading_err_rad,
                   float cross_track_m, float speed_mps)
{
    const float cte_term = atanf(s->k * cross_track_m / (speed_mps + s->softening));
    return clampf(heading_err_rad + cte_term, -s->max_steer_rad, s->max_steer_rad);
}
