/* Auto-extracted DWARF struct definitions */
#ifndef REBREW_DWARF_TYPES_H
#define REBREW_DWARF_TYPES_H
#include <stdint.h>

/* sizeof(struct _IO_FILE) == 152 (0x98) */
struct _IO_FILE {
    /* +0x00 */ int _flags;
    /* +0x04 */ char * _IO_read_ptr;
    /* +0x08 */ char * _IO_read_end;
    /* +0x0c */ char * _IO_read_base;
    /* +0x10 */ char * _IO_write_base;
    /* +0x14 */ char * _IO_write_ptr;
    /* +0x18 */ char * _IO_write_end;
    /* +0x1c */ char * _IO_buf_base;
    /* +0x20 */ char * _IO_buf_end;
    /* +0x24 */ char * _IO_save_base;
    /* +0x28 */ char * _IO_backup_base;
    /* +0x2c */ char * _IO_save_end;
    /* +0x30 */ struct _IO_marker * _markers;
    /* +0x34 */ struct _IO_FILE * _chain;
    /* +0x38 */ int _fileno;
    /* +0x3c */ int _flags2;
    /* +0x40 */ __off_t _old_offset;
    /* +0x44 */ short unsigned int _cur_column;
    /* +0x46 */ signed char _vtable_offset;
    /* +0x47 */ char[] _shortbuf;
    /* +0x48 */ _IO_lock_t * _lock;
    /* +0x50 */ __off64_t _offset;
    /* +0x58 */ void * __pad1;
    /* +0x5c */ void * __pad2;
    /* +0x60 */ void * __pad3;
    /* +0x64 */ void * __pad4;
    /* +0x68 */ size_t __pad5;
    /* +0x6c */ int _mode;
    /* +0x70 */ char[] _unused2;
};

/* sizeof(struct _IO_marker) == 12 (0xc) */
struct _IO_marker {
    /* +0x00 */ struct _IO_marker * _next;
    /* +0x04 */ struct _IO_FILE * _sbuf;
    /* +0x08 */ int _pos;
};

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

/* sizeof(struct __pthread_internal_slist) == 4 (0x4) */
struct __pthread_internal_slist {
    /* +0x00 */ struct __pthread_internal_slist * __next;
};

/* sizeof(struct __pthread_mutex_s) == 24 (0x18) */
struct __pthread_mutex_s {
    /* +0x00 */ int __lock;
    /* +0x04 */ unsigned int __count;
    /* +0x08 */ int __owner;
    /* +0x0c */ int __kind;
    /* +0x10 */ unsigned int __nusers;
    /* +0x14 */ union <anon> <anon>;
};

/* sizeof(struct stat) == 88 (0x58) */
struct stat {
    /* +0x00 */ __dev_t st_dev;
    /* +0x08 */ short unsigned int __pad1;
    /* +0x0c */ __ino_t st_ino;
    /* +0x10 */ __mode_t st_mode;
    /* +0x14 */ __nlink_t st_nlink;
    /* +0x18 */ __uid_t st_uid;
    /* +0x1c */ __gid_t st_gid;
    /* +0x20 */ __dev_t st_rdev;
    /* +0x28 */ short unsigned int __pad2;
    /* +0x2c */ __off_t st_size;
    /* +0x30 */ __blksize_t st_blksize;
    /* +0x34 */ __blkcnt_t st_blocks;
    /* +0x38 */ struct timespec st_atim;
    /* +0x40 */ struct timespec st_mtim;
    /* +0x48 */ struct timespec st_ctim;
    /* +0x50 */ long unsigned int __glibc_reserved4;
    /* +0x54 */ long unsigned int __glibc_reserved5;
};

/* sizeof(struct stat64) == 104 (0x68) */
struct stat64 {
    /* +0x00 */ __dev_t st_dev;
    /* +0x08 */ unsigned int __pad1;
    /* +0x0c */ __ino_t __st_ino;
    /* +0x10 */ __mode_t st_mode;
    /* +0x14 */ __nlink_t st_nlink;
    /* +0x18 */ __uid_t st_uid;
    /* +0x1c */ __gid_t st_gid;
    /* +0x20 */ __dev_t st_rdev;
    /* +0x28 */ unsigned int __pad2;
    /* +0x30 */ __off64_t st_size;
    /* +0x38 */ __blksize_t st_blksize;
    /* +0x40 */ __blkcnt64_t st_blocks;
    /* +0x48 */ struct timespec st_atim;
    /* +0x50 */ struct timespec st_mtim;
    /* +0x58 */ struct timespec st_ctim;
    /* +0x60 */ __ino64_t st_ino;
};

/* sizeof(struct timespec) == 8 (0x8) */
struct timespec {
    /* +0x00 */ __time_t tv_sec;
    /* +0x04 */ __syscall_slong_t tv_nsec;
};

#endif /* REBREW_DWARF_TYPES_H */
