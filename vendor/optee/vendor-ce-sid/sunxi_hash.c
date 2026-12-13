/* SPDX-License-Identifier: BSD-2-Clause */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <trace.h>
#include <tee_api_defines.h>
#include <tee_api_types.h>

struct sunxi_hash_entry {
	char name[16];
	uint8_t hash[32];
};

struct sunxi_hash_entry *sunxi_hash_list;
int sunxi_hash_count;

void sunxi_dump(const void *inbuf, int len);
TEE_Result sunxi_hash_check(const char *name, const uint8_t *hash);
TEE_Result sunxi_hash_get(const char *name, uint8_t *hash_out);

void sunxi_dump(const void *inbuf, int len)
{
	int i;
	const uint8_t *buf = inbuf;
	char line[52];
	char *p = line;

	/* Trace-only helper: NULL/negative len must not deref buf or
	 * read uninitialized stack in the final partial-line flush. */
	if (!inbuf || len <= 0)
		return;
	trace_printf(NULL, 0, TRACE_ERROR, true, "inbuf:%p\n", inbuf);
	for (i = 0; i < len; i++) {
		snprintf(p, 5, "%02x ", buf[i]);
		p += 3;
		if (i % 16 == 15) {
			trace_printf(NULL, 0, TRACE_ERROR, true, "%s\n", line);
			p = line;
		}
	}
	if (i % 16 != 0)
		trace_printf(NULL, 0, TRACE_ERROR, true, "%s\n", line);
}

/* Entry names are fixed 16-byte fields copied by memcpy; they may lack a
 * NUL terminator, so never strlen() them. Compare bounded length instead. */
static bool sunxi_hash_name_matches(const char *name,
				    const struct sunxi_hash_entry *entry)
{
	size_t len;
	size_t entry_len = 0;

	if (!name || !entry)
		return false;
	len = strlen(name);
	if (len > sizeof(entry->name))
		return false;
	while (entry_len < sizeof(entry->name) && entry->name[entry_len])
		entry_len++;
	return len == entry_len && memcmp(name, entry->name, len) == 0;
}

TEE_Result sunxi_hash_check(const char *name, const uint8_t *hash)
{
	int i;

	if (!hash)
		return TEE_ERROR_BAD_PARAMETERS;
	for (i = 0; i < sunxi_hash_count; i++) {
		if (sunxi_hash_name_matches(name, &sunxi_hash_list[i])) {
			if (memcmp(hash, sunxi_hash_list[i].hash, 32) != 0) {
				trace_printf(__func__, 83, TRACE_ERROR, true,
					     "check %s hash failed\n", name);
				trace_printf(__func__, 84, TRACE_ERROR, true,
					     "input hash\n");
				sunxi_dump(hash, 32);
				trace_printf(__func__, 86, TRACE_ERROR, true,
					     "stored hash\n");
				sunxi_dump(sunxi_hash_list[i].hash, 32);
				return TEE_ERROR_SECURITY;
			}
			return TEE_SUCCESS;
		}
	}

	return TEE_ERROR_BAD_PARAMETERS;
}

TEE_Result sunxi_hash_get(const char *name, uint8_t *hash_out)
{
	int i;

	if (!hash_out)
		return TEE_ERROR_BAD_PARAMETERS;
	for (i = 0; i < sunxi_hash_count; i++) {
		if (sunxi_hash_name_matches(name, &sunxi_hash_list[i])) {
			memcpy(hash_out, sunxi_hash_list[i].hash, 32);
			return TEE_SUCCESS;
		}
	}

	return TEE_ERROR_BAD_PARAMETERS;
}
