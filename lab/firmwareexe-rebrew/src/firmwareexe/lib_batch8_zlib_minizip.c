#include <stdint.h>
#include <stddef.h>

extern unsigned long adler32_z(unsigned long adler, const unsigned char *buf, size_t len);

static const uint32_t crc_table[256] = { 0 };

// ADDRESS: FIRMWAREEXE 0x002a6518
unsigned long adler32(unsigned long adler, const unsigned char *buf, unsigned int len)
{
    return adler32_z(adler, buf, len);
}

// ADDRESS: FIRMWAREEXE 0x002a3548
const uint32_t *get_crc_table(void)
{
    return crc_table;
}
