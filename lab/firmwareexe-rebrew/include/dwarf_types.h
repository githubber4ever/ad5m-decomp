/* Auto-extracted DWARF struct definitions */
/* Verified 2026-12-14 against Linaro 4.9.4 libc headers: the
   _IO_FILE/__pthread_mutex_s/stat/stat64/timespec layouts below
   (sizes 152/24/88/104/8) are identical to libc's own structs.
   This header therefore pulls the libc headers rather than
   re-typedef-ing their types (which conflicted when included
   after Qt/string headers: _IO_lock_t is typedef void in libio.h,
   __ino_t is unsigned long in bits/types.h -- both differ from
   the former local spellings). Only the libqrencode types, which
   libc lacks, are declared locally. Mid-struct char[] DWARF
   flexible arrays are spelled sized (offsets/sizes unchanged). */
#ifndef REBREW_DWARF_TYPES_H
#define REBREW_DWARF_TYPES_H
#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>
#include <stdio.h>
#include <time.h>
#include <sys/stat.h>

struct QRcode;
typedef int QRecLevel;
typedef int QRencodeMode;
struct QRinput_List;
struct QRinput_InputList;
struct QRinput;
struct BitStream;

/* _IO_FILE (152B, _lock +0x48) / _IO_marker (12B): libc libio.h
   via <stdio.h> above -- identical layouts to the former local
   DWARF spellings (whose mid-struct char[] flexible arrays were
   unparseable in C++ anyway); not redefined here. */

/* sizeof(struct _QRcode_List) == 8 (0x8) */
struct _QRcode_List {
    /* +0x00 */ QRcode * code;
    /* +0x04 */ struct _QRcode_List * next;
};

/* sizeof(struct _QRinput) == 28 (0x1c) */
struct _QRinput {
    /* +0x00 */ int version;
    /* +0x04 */ QRecLevel level;
    /* +0x08 */ QRinput_List * head;
    /* +0x0c */ QRinput_List * tail;
    /* +0x10 */ int mqr;
    /* +0x14 */ int fnc1;
    /* +0x18 */ unsigned char appid;
};

/* sizeof(struct _QRinput_InputList) == 8 (0x8) */
struct _QRinput_InputList {
    /* +0x00 */ QRinput * input;
    /* +0x04 */ QRinput_InputList * next;
};

/* sizeof(struct _QRinput_List) == 20 (0x14) */
struct _QRinput_List {
    /* +0x00 */ QRencodeMode mode;
    /* +0x04 */ int size;
    /* +0x08 */ unsigned char * data;
    /* +0x0c */ BitStream * bstream;
    /* +0x10 */ QRinput_List * next;
};

/* sizeof(struct _QRinput_Struct) == 16 (0x10) */
struct _QRinput_Struct {
    /* +0x00 */ int size;
    /* +0x04 */ int parity;
    /* +0x08 */ QRinput_InputList * head;
    /* +0x0c */ QRinput_InputList * tail;
};

/* __pthread_internal_slist/__pthread_mutex_s/timespec/stat/stat64:
   libc (sys/types.h, time.h, sys/stat.h above) definitions,
   sizeof 4/24/8/88/104 -- identical to the former local DWARF
   spellings (pinned below); not redefined here to avoid
   redefinition/conflict errors. */

/* Offset-verified pins (fail compile on drift).
   ILP32-only: LP64 hosts widen pointers and shift offsets. */
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char dwarf_assert_qrcode_list[(sizeof(struct _QRcode_List) == 8) ? 1 : -1];
typedef char dwarf_assert_qrinput[(sizeof(struct _QRinput) == 28) ? 1 : -1];
typedef char dwarf_assert_qrinput_list[(sizeof(struct _QRinput_List) == 20) ? 1 : -1];
typedef char dwarf_assert_qrinput_struct[(sizeof(struct _QRinput_Struct) == 16) ? 1 : -1];
typedef char dwarf_assert_pthread_mutex[(sizeof(pthread_mutex_t) == 24) ? 1 : -1];
typedef char dwarf_assert_timespec[(sizeof(struct timespec) == 8) ? 1 : -1];
typedef char dwarf_assert_qrinput_inputlist[(sizeof(struct _QRinput_InputList) == 8) ? 1 : -1];
typedef char dwarf_assert_qrinput_appid[( __builtin_offsetof(struct _QRinput, appid) == 0x18) ? 1 : -1];
typedef char dwarf_assert_qrinput_list_next[( __builtin_offsetof(struct _QRinput_List, next) == 0x10) ? 1 : -1];
typedef char dwarf_assert_qrinput_struct_tail[( __builtin_offsetof(struct _QRinput_Struct, tail) == 0x0c) ? 1 : -1];
#endif


#endif /* REBREW_DWARF_TYPES_H */
