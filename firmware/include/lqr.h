#ifndef LQR_H
#define LQR_H
/* Discrete LQR state feedback u = -K x for the lateral error model
 * x = [cross_track, cross_track_rate]. K is precomputed offline (DARE)
 * and stored in flash — the MCU only does the multiply. */
typedef struct {
    float k1, k2;       /* gain row */
    float u_min, u_max;
} lqr_t;

void  lqr_init(lqr_t *l, float k1, float k2, float u_min, float u_max);
float lqr_step(const lqr_t *l, float e, float e_dot);
/* One simulated plant step (double integrator, dt) for SIL validation */
void  lqr_plant_step(float *e, float *e_dot, float u, float dt);
#endif
