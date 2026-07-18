#include "cycle_monitor.h"

void cyc_init(cycle_mon_t *m, uint32_t budget_us)
{
    m->budget_us = budget_us;
    m->wcet_us = 0;
    m->overruns = 0;
    m->cycles = 0;
    m->total_us = 0;
}

int cyc_report(cycle_mon_t *m, uint32_t exec_us)
{
    m->cycles++;
    m->total_us += exec_us;
    if (exec_us > m->wcet_us) m->wcet_us = exec_us;
    if (exec_us > m->budget_us) { m->overruns++; return 0; }
    return 1;
}

uint32_t cyc_avg_us(const cycle_mon_t *m)
{
    return m->cycles ? (uint32_t)(m->total_us / m->cycles) : 0;
}
