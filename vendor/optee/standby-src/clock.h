#ifndef STANDBY_CLOCK_H
#define STANDBY_CLOCK_H
#include <stdint.h>
#include <stddef.h>

struct standby_clock_context {
    uint32_t address;
    uint8_t source, divider_n, divider_m, saved;
};
/* clock.S walks 6 contexts at stride 8 (add r6,#48; add r4,#8):
 * +4/+5/+6 = source/divider_n/divider_m, +7 = saved flag. */
_Static_assert(sizeof(struct standby_clock_context) == 8,
               "standby clock context size");
_Static_assert(offsetof(struct standby_clock_context, source) == 4,
               "standby clock source offset");
_Static_assert(offsetof(struct standby_clock_context, saved) == 7,
               "standby clock saved offset");
extern const uint32_t standby_clock_registers[8];
extern struct standby_clock_context standby_clock_contexts[6];
extern uint32_t standby_clock_saved_aux;
extern const uint32_t standby_sram_parameters_address;
void standby_clock_select(unsigned mode);
void standby_clock_enter(void);
void standby_clock_leave(void);
#endif
