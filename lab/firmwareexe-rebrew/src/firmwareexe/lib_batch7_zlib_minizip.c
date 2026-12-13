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

extern const char *const z_errmsg[10];
extern unzFile unzOpenInternal(const void *path, void *pzlib_filefunc64_32_def, int is64bitOpenFunction);
extern int zipCloseFileInZipRaw(zipFile file, uLong uncompressed_size, uLong crc32);
extern zipFile zipOpen3(const void *pathname, int append, void *globalcomment, void *pzlib_filefunc64_32_def);
extern int unzOpenCurrentFile3(unzFile file, int *method, int *level, int raw, const char *password);
extern int unzSetOffset64(unzFile file, ZPOS64_T pos);
extern ZPOS64_T unzGetOffset64(unzFile file);

// TU layout: LIBRARY wrappers in VA order grouped by upstream TU:
// zutil.c (zlibVersion/zError/zcalloc/zcfree), unzip.c (unzOpen*,
// unzOpenCurrentFile*, unzGetOffset/unzSetOffset), zip.c (zipOpen*,
// zipCloseFileInZip), ioapi.c (*_file_func). Each wrapper is a thin
// forwarder to the Internal/64 variant in its upstream TU; keep
// LIBRARY attribution (rebrew-functions.toml kind=LIBRARY).

// --- zutil.c ---
// ADDRESS: FIRMWAREEXE 0x002a61f0
const char *zlibVersion(void)
{
    return "1.2.11";
}

// ADDRESS: FIRMWAREEXE 0x002a6200
const char *zError(int err)
{
    return z_errmsg[2 - err];
}

// ADDRESS: FIRMWAREEXE 0x002a6214
voidpf zcalloc(voidpf opaque, unsigned items, unsigned size)
{
    (void)opaque;
    return malloc((size_t)items * (size_t)size);
}

// ADDRESS: FIRMWAREEXE 0x002a621c
void zcfree(voidpf opaque, voidpf ptr)
{
    (void)opaque;
    free(ptr);
}

// --- unzip.c ---
// ADDRESS: FIRMWAREEXE 0x002a7f90
unzFile unzOpen(const char *path)
{
    return unzOpenInternal(path, NULL, 0);
}

// ADDRESS: FIRMWAREEXE 0x002a7fac
unzFile unzOpen64(const void *path)
{
    return unzOpenInternal(path, NULL, 1);
}

// ADDRESS: FIRMWAREEXE 0x002a93d8
int unzOpenCurrentFile(unzFile file)
{
    return unzOpenCurrentFile3(file, NULL, NULL, 0, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002a93fc
int unzOpenCurrentFilePassword(unzFile file, const char *password)
{
    return unzOpenCurrentFile3(file, NULL, NULL, 0, password);
}

// ADDRESS: FIRMWAREEXE 0x002a9420
int unzOpenCurrentFile2(unzFile file, int *method, int *level, int raw)
{
    return unzOpenCurrentFile3(file, method, level, raw, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002a9c10
uLong unzGetOffset(unzFile file)
{
    ZPOS64_T offset64;
    if (file == NULL)
        return 0;
    offset64 = unzGetOffset64(file);
    return (uLong)offset64;
}

// ADDRESS: FIRMWAREEXE 0x002a9cb8
int unzSetOffset(unzFile file, uLong pos)
{
    return unzSetOffset64(file, pos);
}

// --- zip.c ---
// ADDRESS: FIRMWAREEXE 0x002ab390
zipFile zipOpen(const char *pathname, int append)
{
    return zipOpen3((const void *)pathname, append, NULL, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002ab3b0
zipFile zipOpen64(const void *pathname, int append)
{
    return zipOpen3(pathname, append, NULL, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002ac8c4
int zipCloseFileInZip(zipFile file)
{
    return zipCloseFileInZipRaw(file, 0, 0);
}

// --- ioapi.c ---
// ADDRESS: FIRMWAREEXE 0x002ad238
uLong fread_file_func(voidpf opaque, voidpf stream, void *buf, uLong size)
{
    uLong ret;
    (void)opaque;
    ret = (uLong)fread(buf, 1, (size_t)size, (FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad260
uLong fwrite_file_func(voidpf opaque, voidpf stream, const void *buf, uLong size)
{
    uLong ret;
    (void)opaque;
    ret = (uLong)fwrite(buf, 1, (size_t)size, (FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad288
long ftell_file_func(voidpf opaque, voidpf stream)
{
    long ret;
    (void)opaque;
    ret = ftell((FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad394
int fclose_file_func(voidpf opaque, voidpf stream)
{
    int ret;
    (void)opaque;
    ret = fclose((FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad3b0
int ferror_file_func(voidpf opaque, voidpf stream)
{
    int ret;
    (void)opaque;
    ret = ferror((FILE *)stream);
    return ret;
}

