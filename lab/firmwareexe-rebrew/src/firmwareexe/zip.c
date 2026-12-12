#include <stddef.h>
#include <stdint.h>

typedef uint64_t ZPOS64_T;

typedef struct linkedlist_data_s {
    void *first_block;
    void *last_block;
} linkedlist_data;

// ADDRESS: FIRMWAREEXE 0x002a9fe8
void init_linkedlist(linkedlist_data *ll)
{
    ll->first_block = ll->last_block = NULL;
}

// ADDRESS: FIRMWAREEXE 0x002aa1bc
void zip64local_putValue_inmemory(void *dest, ZPOS64_T x, int nbByte)
{
    unsigned char *buf = (unsigned char *)dest;
    int n;
    for (n = 0; n < nbByte; n++) {
        buf[n] = (unsigned char)(x & 0xff);
        x >>= 8;
    }

    if (x != 0) {
        for (n = 0; n < nbByte; n++) {
            buf[n] = 0xff;
        }
    }
}
