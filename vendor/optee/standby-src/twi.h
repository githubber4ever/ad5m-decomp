#ifndef STANDBY_TWI_H
#define STANDBY_TWI_H
#include <stdint.h>

/* standby_twi_transfer is declared in pmic.h (the public PMIC/TWI
 * interface); do not redeclare it here or the two headers can drift.
 * The guest harness includes both headers. */
struct standby_twi_state {
    volatile uint32_t *base;
    uint32_t divider, control;
};
extern struct standby_twi_state standby_twi_state;
extern volatile uint32_t * const standby_twi_bases[5];
int standby_twi_init(unsigned index);
void standby_twi_set_divider(void);
int standby_twi_restore(void);
int standby_twi_stop(void);
#endif
