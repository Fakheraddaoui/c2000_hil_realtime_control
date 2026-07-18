#include "lqr.h"

static float clampf(float v, float lo, float hi)
{ return v < lo ? lo : (v > hi ? hi : v); }

void lqr_init(lqr_t *l, float k1, float k2, float u_min, float u_max)
{
    l->k1 = k1; l->k2 = k2;
    l->u_min = u_min; l->u_max = u_max;
}

float lqr_step(const lqr_t *l, float e, float e_dot)
{
    return clampf(-(l->k1 * e + l->k2 * e_dot), l->u_min, l->u_max);
}

void lqr_plant_step(float *e, float *e_dot, float u, float dt)
{
    *e     += *e_dot * dt;
    *e_dot += u * dt;
}
