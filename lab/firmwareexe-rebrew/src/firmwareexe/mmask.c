#include <stddef.h>

#define MASKMAKER(__exp__) \
    int x, y; \
\
    for (y = 0; y < width; y++) { \
        for (x = 0; x < width; x++) { \
            if (*s & 0x80) { \
                *d = *s; \
            } else { \
                *d = *s ^ ((__exp__) == 0); \
            } \
            s++; d++; \
        } \
    }

// ADDRESS: FIRMWAREEXE 0x002d60dc
// SYMBOL: Mask_mask0
void MMask_mask0(int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER(y & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d6120
// SYMBOL: Mask_mask1
void MMask_mask1(int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER(((y / 2) + (x / 3)) & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d618c
// SYMBOL: Mask_mask2
void MMask_mask2(int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER((((x * y) & 1) + (x * y) % 3) & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d61ec
// SYMBOL: Mask_mask3
void MMask_mask3(int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER((((x + y) & 1) + ((x * y) % 3)) & 1)
}
