/* SPDX-License-Identifier: BSD-2-Clause */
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

/* Fixed 32-byte digest/compare length (sunxi_hash_entry.hash[32]). */
#define SUNXI_HASH_LEN 32U

/* Entry names may fill all 16 bytes with no NUL (installer copies
 * verbatim); strlen() on them would overread into the digest. */
static int sunxi_hash_name_eq(const char *name, const char entry_name[16])
{
	size_t name_len;

	if (!name)
		return 0;
	name_len = strlen(name);
	const char *nul = memchr(entry_name, 0, 16);
	size_t entry_len = nul ? (size_t)(nul - entry_name) : 16;

	return name_len == entry_len && memcmp(name, entry_name, entry_len) == 0;
}

void sunxi_dump(const void *inbuf, int len);
TEE_Result sunxi_hash_check(const char *name, const uint8_t *hash);
TEE_Result sunxi_hash_get(const char *name, uint8_t *hash_out);

void sunxi_dump(const void *inbuf, int len)
{
	int i;
	const uint8_t *buf = inbuf;
	char line[52];
	char *p = line;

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

TEE_Result sunxi_hash_check(const char *name, const uint8_t *hash)
{
	int i;

	if (!name || !hash || !sunxi_hash_list || sunxi_hash_count < 0)
		return TEE_ERROR_BAD_PARAMETERS;

	for (i = 0; i < sunxi_hash_count; i++) {
		if (sunxi_hash_name_eq(name, sunxi_hash_list[i].name)) {
			if (memcmp(hash, sunxi_hash_list[i].hash, SUNXI_HASH_LEN) != 0) {
				trace_printf(__func__, 83, TRACE_ERROR, true,
					     "check %s hash failed\n", name);
				trace_printf(__func__, 84, TRACE_ERROR, true,
					     "input hash\n");
				sunxi_dump(hash, SUNXI_HASH_LEN);
				trace_printf(__func__, 86, TRACE_ERROR, true,
					     "stored hash\n");
				sunxi_dump(sunxi_hash_list[i].hash, SUNXI_HASH_LEN);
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

	if (!name || !hash_out || !sunxi_hash_list || sunxi_hash_count < 0)
		return TEE_ERROR_BAD_PARAMETERS;

	for (i = 0; i < sunxi_hash_count; i++) {
		if (sunxi_hash_name_eq(name, sunxi_hash_list[i].name)) {
			memcpy(hash_out, sunxi_hash_list[i].hash, SUNXI_HASH_LEN);
			return TEE_SUCCESS;
		}
	}

	return TEE_ERROR_BAD_PARAMETERS;
}
