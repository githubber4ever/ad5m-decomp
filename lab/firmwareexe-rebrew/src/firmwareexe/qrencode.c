#include <stddef.h>

typedef struct _QRcode QRcode;

typedef struct _QRcode_List {
    QRcode *code;
    struct _QRcode_List *next;
} QRcode_List;

typedef enum {
    QR_MODE_NUL = -1,
    QR_MODE_NUM = 0,
    QR_MODE_AN,
    QR_MODE_8,
    QR_MODE_KANJI,
    QR_MODE_STRUCTURE,
    QR_MODE_ECI,
    QR_MODE_FNC1FIRST,
    QR_MODE_FNC1SECOND,
} QRencodeMode;

// ADDRESS: FIRMWAREEXE 0x002d3834
int QRcode_List_size(QRcode_List *qrlist)
{
    QRcode_List *list = qrlist;
    int size = 0;

    while (list != NULL) {
        size++;
        list = list->next;
    }

    return size;
}

// ADDRESS: FIRMWAREEXE 0x002d39c8
void QRcode_APIVersion(int *major_version, int *minor_version, int *micro_version)
{
    if (major_version != NULL) {
        *major_version = 4;
    }
    if (minor_version != NULL) {
        *minor_version = 0;
    }
    if (micro_version != NULL) {
        *micro_version = 2;
    }
}

// ADDRESS: FIRMWAREEXE 0x002d3b28
int QRinput_isSplittableMode(QRencodeMode mode)
{
    return (mode >= QR_MODE_NUM && mode <= QR_MODE_KANJI);
}

// ADDRESS: FIRMWAREEXE 0x002d3cf4
int QRinput_estimateBitsModeNum(int size)
{
    int w;
    int bits;

    w = size / 3;
    bits = w * 10;
    switch (size - w * 3) {
        case 1:
            bits += 4;
            break;
        case 2:
            bits += 7;
            break;
        default:
            break;
    }

    return bits;
}

// ADDRESS: FIRMWAREEXE 0x002d3d24
int QRinput_estimateBitsModeAn(int size)
{
    int w;
    int bits;

    w = size / 2;
    bits = w * 11;
    if (size & 1) {
        bits += 6;
    }

    return bits;
}

// ADDRESS: FIRMWAREEXE 0x002d3d3c
int QRinput_estimateBitsMode8(int size)
{
    return size * 8;
}

// ADDRESS: FIRMWAREEXE 0x002d3d40
int QRinput_estimateBitsModeKanji(int size)
{
    return (size / 2) * 13;
}
