#ifndef STANDBY_PARAMETERS_H
#define STANDBY_PARAMETERS_H
#include <stddef.h>
#include <stdint.h>

/* The BSP dram_v2.h defines this 24-word prefix; the extension ABI is partly unknown. */
struct standby_dram_parameters {
    uint32_t clock, type, zq, odt;
    uint32_t geometry1, geometry2;
    uint32_t mode[4];
    uint32_t timing[14];
};
struct standby_parameters {
    struct standby_dram_parameters dram;
    /* shortcut: extension meanings remain unrecovered, name slots when caller-ABI evidence identifies them. */
    uint32_t extension[36];
};
extern struct standby_parameters standby_parameters;

/* Layout pins: entry.S loads/stores words at +128/+132/+136/+140/+144/
 * +148/+152/+156 (checksum at +140/+144, flag at +152, delays at
 * +128/+132/+136/+148/+156) and parameters.c asserts 96B/240B sizes.
 * Those offsets fall in extension[] (dram is 96B); pinning them in the
 * header (not only in parameters.c) keeps every includer honest. */
_Static_assert(sizeof(struct standby_dram_parameters) == 96, "BSP DRAM prefix");
_Static_assert(sizeof(struct standby_parameters) == 240, "Observed parameter/entry ABI");
_Static_assert(offsetof(struct standby_parameters, extension) == 96, "extension at +96");
_Static_assert(offsetof(struct standby_parameters, extension) + 4 * 8 == 128, "entry +128 slot");
_Static_assert(offsetof(struct standby_parameters, extension) + 4 * 9 == 132, "entry +132 slot");
_Static_assert(offsetof(struct standby_parameters, extension) + 4 * 10 == 136, "entry +136 slot");
_Static_assert(offsetof(struct standby_parameters, extension) + 4 * 11 == 140, "entry checksum +140 slot");
_Static_assert(offsetof(struct standby_parameters, extension) + 4 * 12 == 144, "entry checksum +144 slot");
_Static_assert(offsetof(struct standby_parameters, extension) + 4 * 13 == 148, "entry +148 slot");
_Static_assert(offsetof(struct standby_parameters, extension) + 4 * 14 == 152, "entry flag +152 slot");
_Static_assert(offsetof(struct standby_parameters, extension) + 4 * 15 == 156, "entry +156 slot");
#endif
