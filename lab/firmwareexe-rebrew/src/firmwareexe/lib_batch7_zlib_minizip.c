#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

typedef void *voidp;
typedef const void *voidpc;
typedef void *voidpf;
typedef void *unzFile;
typedef void *zipFile;
typedef unsigned long uLong;
typedef uint64_t ZPOS64_T;

// z_errmsg: 40B GLOBAL OBJECT .rodata (sec 15) @0x61542c in
// firmwareExe .symtab (10 pointers; entries 2 and 9 point at the
// empty string @0x3a7d10). C linkage: element type fixes 4B stride.
extern const char *const z_errmsg[10];
extern unzFile unzOpenInternal(const void *path, void *pzlib_filefunc64_32_def, int is64bitOpenFunction);
extern int zipCloseFileInZipRaw(zipFile file, uLong uncompressed_size, uLong crc32);
extern zipFile zipOpen3(const void *pathname, int append, void *globalcomment, void *pzlib_filefunc64_32_def);
extern int unzOpenCurrentFile3(unzFile file, int *method, int *level, int raw, const char *password);
extern int unzSetOffset64(unzFile file, ZPOS64_T pos);
extern ZPOS64_T unzGetOffset64(unzFile file);

// Stock unzip.c crypt build (rebrew match-lib probe, 6.154.0):
// pinned zlib 1.2.11 unzip.c forces NOUNCRYPT, shrinking
// unzOpenCurrentFile3/unzReadCurrentFile/unzOpenInternal at -O0 to
// 638B/888B/1384B vs stock 894B/1010B/1388B. Stock includes the
// password crypt path (decrypt_byte/update_keys calls), so stock
// used a variant without the forced NOUNCRYPT; that variant at
// -O0 matches all three RELOC (3292B new). Registration needs
// match-lib --apply (toml lane); wrappers in this TU stay bound.

// TU boundary (consolidation review): wrap-only LIBRARY TU (see layout
// note below), per-function bindings in rebrew-functions.toml: zutil.c
// wrappers @0x002a61f0..0x002a621c at -O2, minizip unzip/zip/ioapi
// wrappers @0x002a7f90..0x002ad3b0 at -O0. Already consolidated by
// upstream TU grouping; do not merge the -O2 zutil group with the -O0
// minizip group into crc32.c/zutil.c/unzip.c/zip.c/ioapi.c homes
// without a rebrew rebind with binary+toolchain, and do not merge
// across that -O2/-O0 boundary.
//
// TU layout: LIBRARY wrappers in VA order grouped by upstream TU:
// zutil.c (zlibVersion/zError/zcalloc/zcfree), unzip.c (unzOpen*,
// unzOpenCurrentFile*, unzGetOffset/unzSetOffset), zip.c (zipOpen*,
// zipCloseFileInZip), ioapi.c (*_file_func). Each wrapper is a thin
// forwarder to the Internal/64 variant in its upstream TU; keep
// LIBRARY attribution (rebrew-functions.toml kind=LIBRARY).

// --- zutil.c ---
// ADDRESS: FIRMWAREEXE 0x002a61f0
// SYMBOL: zlibVersion
const char *zlibVersion(void)
{
    return "1.2.11";
}

// ADDRESS: FIRMWAREEXE 0x002a6200
// SYMBOL: zError
const char *zError(int err)
{
    return z_errmsg[2 - err];
}

// ADDRESS: FIRMWAREEXE 0x002a6214
// SYMBOL: zcalloc
voidpf zcalloc(voidpf opaque, unsigned items, unsigned size)
{
    (void)opaque;
    return malloc((size_t)items * (size_t)size);
}

// ADDRESS: FIRMWAREEXE 0x002a621c
// SYMBOL: zcfree
void zcfree(voidpf opaque, voidpf ptr)
{
    (void)opaque;
    free(ptr);
}

// --- unzip.c ---
// ADDRESS: FIRMWAREEXE 0x002a7f90
// SYMBOL: unzOpen
unzFile unzOpen(const char *path)
{
    return unzOpenInternal(path, NULL, 0);
}

// ADDRESS: FIRMWAREEXE 0x002a7fac
// SYMBOL: unzOpen64
unzFile unzOpen64(const void *path)
{
    return unzOpenInternal(path, NULL, 1);
}

// ADDRESS: FIRMWAREEXE 0x002a93d8
// SYMBOL: unzOpenCurrentFile
int unzOpenCurrentFile(unzFile file)
{
    return unzOpenCurrentFile3(file, NULL, NULL, 0, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002a93fc
// SYMBOL: unzOpenCurrentFilePassword
int unzOpenCurrentFilePassword(unzFile file, const char *password)
{
    return unzOpenCurrentFile3(file, NULL, NULL, 0, password);
}

// ADDRESS: FIRMWAREEXE 0x002a9420
// SYMBOL: unzOpenCurrentFile2
int unzOpenCurrentFile2(unzFile file, int *method, int *level, int raw)
{
    return unzOpenCurrentFile3(file, method, level, raw, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002a9c10
// SYMBOL: unzGetOffset
uLong unzGetOffset(unzFile file)
{
    ZPOS64_T offset64;
    if (file == NULL)
        return 0;
    offset64 = unzGetOffset64(file);
    return (uLong)offset64;
}

// ADDRESS: FIRMWAREEXE 0x002a9cb8
// SYMBOL: unzSetOffset
int unzSetOffset(unzFile file, uLong pos)
{
    return unzSetOffset64(file, pos);
}

// --- zip.c ---
// ADDRESS: FIRMWAREEXE 0x002ab390
// SYMBOL: zipOpen
zipFile zipOpen(const char *pathname, int append)
{
    return zipOpen3((const void *)pathname, append, NULL, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002ab3b0
// SYMBOL: zipOpen64
zipFile zipOpen64(const void *pathname, int append)
{
    return zipOpen3(pathname, append, NULL, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002ac8c4
// SYMBOL: zipCloseFileInZip
int zipCloseFileInZip(zipFile file)
{
    return zipCloseFileInZipRaw(file, 0, 0);
}

// --- ioapi.c ---
// ADDRESS: FIRMWAREEXE 0x002ad238
// SYMBOL: fread_file_func
uLong fread_file_func(voidpf opaque, voidpf stream, void *buf, uLong size)
{
    uLong ret;
    (void)opaque;
    ret = (uLong)fread(buf, 1, (size_t)size, (FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad260
// SYMBOL: fwrite_file_func
uLong fwrite_file_func(voidpf opaque, voidpf stream, const void *buf, uLong size)
{
    uLong ret;
    (void)opaque;
    ret = (uLong)fwrite(buf, 1, (size_t)size, (FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad288
// SYMBOL: ftell_file_func
long ftell_file_func(voidpf opaque, voidpf stream)
{
    long ret;
    (void)opaque;
    ret = ftell((FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad394
// SYMBOL: fclose_file_func
int fclose_file_func(voidpf opaque, voidpf stream)
{
    int ret;
    (void)opaque;
    ret = fclose((FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad3b0
// SYMBOL: ferror_file_func
int ferror_file_func(voidpf opaque, voidpf stream)
{
    int ret;
    (void)opaque;
    ret = ferror((FILE *)stream);
    return ret;
}

