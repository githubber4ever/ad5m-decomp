#ifndef REFORGE_STANDBY_STATE_H
#define REFORGE_STANDBY_STATE_H
#include <stddef.h>
#include <stdint.h>
struct standby_host_settings {
    uint8_t enabled;
    uint32_t argument1;
    uint32_t argument2;
    uint32_t wakeup_ms;
};
extern struct standby_host_settings standby_host_settings;
extern uint32_t standby_host_request[32]; /* 1024 wake IRQ bits; IRQ35 selects audio standby. */
extern uint8_t standby_host_configuration[240];
/* ABI pinned in standby-state.c; mirrored here so header-only includers
 * (tests, asm-adjacent C) fail on drift instead of silently mislaying out. */
_Static_assert(sizeof(struct standby_host_settings) == 16, "Original settings ABI");
_Static_assert(offsetof(struct standby_host_settings, enabled) == 0, "enabled slot");
_Static_assert(offsetof(struct standby_host_settings, argument2) == 8, "argument2 slot");
_Static_assert(offsetof(struct standby_host_settings, argument1) == 4, "Original argument1 slot");
_Static_assert(offsetof(struct standby_host_settings, wakeup_ms) == 12, "Original timeout slot");
_Static_assert(sizeof(standby_host_request) == 128, "standby_host_request must be 32 words (1024 wake IRQ bits)");
_Static_assert(sizeof(standby_host_configuration) == 240, "Original standby configuration ABI");
#endif
