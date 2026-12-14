#ifndef STANDBY_PMIC_DATA_H
#define STANDBY_PMIC_DATA_H
#include <stddef.h>
#include <stdint.h>

struct standby_pmic_range {
    uint32_t minimum_uv, first_code, last_code, step_uv;
};
struct standby_pmic_entry {
    uint32_t minimum_uv, maximum_uv, step_uv;
    uint32_t voltage_reg, voltage_bits, control_reg, control_mask;
    uint32_t enable_value, disable_value;
    const struct standby_pmic_range *ranges;
    int32_t range_count;
    uint32_t reserved;
};
struct standby_pmic_device {
    uint32_t address, reserved, count;
    const struct standby_pmic_entry *entries;
};
extern const struct standby_pmic_range standby_pmic_ranges_1[2];
extern const struct standby_pmic_range standby_pmic_ranges_2[3];
extern const struct standby_pmic_range standby_pmic_ranges_3[2];
extern const struct standby_pmic_entry standby_pmic_entries[16];
extern struct standby_pmic_device standby_pmic_device;
/* descriptor.S: count at +8, entries at +12, stride 48 (entry size below);
 * returns entries[index] or NULL, bit0 selects entries[0] unconditionally. */
const struct standby_pmic_entry *standby_find_descriptor(const struct standby_pmic_device *device, unsigned flags);
/* Stock layout is ILP32 (ARM): entry 48B, device 16B (pmic-data.c asserts).
 * On LP64 hosts pointers widen (56B/24B), so only pin the ARM sizes there. */
#if defined(__ILP32__) || (defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4)
_Static_assert(sizeof(struct standby_pmic_range) == 16, "ARM range layout");
_Static_assert(sizeof(struct standby_pmic_entry) == 48, "ARM entry layout");
_Static_assert(sizeof(struct standby_pmic_device) == 16, "ARM device layout");
_Static_assert(offsetof(struct standby_pmic_entry, ranges) == 36, "entry ranges +0x24");
_Static_assert(offsetof(struct standby_pmic_entry, range_count) == 40, "entry range_count +0x28");
_Static_assert(offsetof(struct standby_pmic_device, entries) == 12, "device entries +0x0c");
#endif
#endif
