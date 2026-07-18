#ifndef STANLEY_H
#define STANLEY_H
/* Stanley front-axle path tracking law:
 * delta = heading_error + atan(k * cross_track / (v + eps)), clamped to max steer. */
typedef struct {
    float k;            /* cross-track gain */
    float max_steer_rad;
    float softening;    /* eps added to speed to avoid div-by-zero */
} stanley_t;

void  stanley_init(stanley_t *s, float k, float max_steer_rad, float softening);
float stanley_step(const stanley_t *s, float heading_err_rad,
                   float cross_track_m, float speed_mps);
#endif
