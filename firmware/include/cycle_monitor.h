#ifndef CYCLE_MONITOR_H
#define CYCLE_MONITOR_H
/* Deterministic-execution monitor for the 1 kHz CPU1 control ISR.
 * Tracks worst-case execution time and deadline overruns against the budget —
 * on the C2000 the timestamps come from the free-running EPWM timer. */
#include <stdint.h>

typedef struct {
    uint32_t budget_us;
    uint32_t wcet_us;        /* worst case observed */
    uint32_t overruns;
    uint32_t cycles;
    uint64_t total_us;       /* for average */
} cycle_mon_t;

void     cyc_init(cycle_mon_t *m, uint32_t budget_us);
/* Report one ISR execution time. Returns 1 if within budget. */
int      cyc_report(cycle_mon_t *m, uint32_t exec_us);
uint32_t cyc_avg_us(const cycle_mon_t *m);
#endif
