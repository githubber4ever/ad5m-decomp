#ifndef STANDBY_TWI_H
#define STANDBY_TWI_H
#include <stddef.h>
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
/* Stock layout is ILP32 (ARM): state 12B, divider at +4, control at +8
 * (linked standby.elf standby_twi_state size 12 at 0x22290). The struct
 * holds a pointer, so on LP64 hosts it widens (16B, +8/+12); pin the ARM
 * sizes there only, mirroring pmic-data.h. */
#if defined(__ILP32__) || (defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4)
_Static_assert(sizeof(struct standby_twi_state) == 12, "ARM twi state layout");
_Static_assert(offsetof(struct standby_twi_state, divider) == 4, "twi divider +4");
_Static_assert(offsetof(struct standby_twi_state, control) == 8, "twi control +8");
#endif
int standby_twi_init(unsigned index);
void standby_twi_set_divider(void);
int standby_twi_restore(void);
int standby_twi_stop(void);
#endif
