#include <stddef.h>
#include <stdint.h>

/* TU layout: minizip unzip.c consolidated home, -O0 (toml rows;
   31 of 33 anchored rows are LIBRARY "minizip (zlib 1.2.11)";
   unz64local_GetCurrentFileInfoInternal 0x002a8164 and
   unz64local_CheckCurrentFileCoherencyHeader 0x002a8d90 are
   kindless test verdicts -- upstream minizip, not FUNCTION
   mis-tags; promoting them needs the toml-owning lane's metadata
   CLI write, not this TU. Dry-run match-lib of this TU at -O0:
   34 matched (17 EXACT + 17 RELOC, 8770B), probe only.).
   Consolidation note: this file is the class-owned TU for upstream
   unzip.c, VA-ordered 0x002a6fd0..0x002a9ce0. The unzip.c bodies still
   bound in zip.c (unzOpen2 0x002a7ef8 / unzOpen2_64 0x002a7f3c /
   unzSetOffset64 0x002a9c38) and the unzip.c wrappers still bound in
   lib_batch7_zlib_minizip.c (unzOpen 0x002a7f90 / unzOpen64 0x002a7fac /
   unzOpenCurrentFile* 0x002a93d8..0x002a9420 / unzGetOffset 0x002a9c10 /
   unzSetOffset 0x002a9cb8) belong in this TU by .symtab VA contiguity
   (unzip.c FILE block 0x002a6f9c..0x002a9c38) and share this file's -O0
   flags; duplicating their ADDRESS anchors here conflicts with the
   stored toml bindings (verified: rebrew test errors on anchor
   conflict, and zip.c/lib_batch7 scans fail too), so a rebrew rehome
   must move the toml rows and delete the sibling bodies atomically in
   a run allowed to edit those files and rebrew-functions.toml.
   Bodies here stay VA-ordered (update_keys 0x002a6fd0..decrypt_byte
   0x002a9ce0; init_keys 0x002a7064, unz64local_getShort
   0x002a7118, unz64local_getLong 0x002a717c and
   unz64local_getLong64 0x002a7220 are sourced here alongside their
   sourceless match-lib EXACT rows, whose kind/note they do not
   change; getLong's <<24 term keeps += and the <<56 term of
   getLong64 keeps |= per stock orr/add codegen). Verified in
   firmwareExe .symtab (nm -S): FILE locals
   decrypt_byte 0x002a6f9c / update_keys 0x002a6fd0 / init_keys
   0x002a7064 / unz64local_getByte 0x002a70c0 are contiguous; globals
   unzGetGlobalInfo64 0x002a8018 / unzGetGlobalInfo 0x002a804c /
   unz64local_DosDateToTmuDate 0x002a8088 are contiguous; unztell
   0x002a9890 / unztell64 0x002a98cc / unzeof 0x002a9914 are
   contiguous. decrypt_byte's bound row 0x002a9ce0 is the zip.c FILE
   twin (zip.c locals 0x002a9ce0..), so it sits last by VA as the unz
   decrypt helper shared shape; the unzip.c FILE decrypt_byte twin at
   0x002a6f9c is a sourceless match-lib LIBRARY row (no source body
   here; rebrew-functions.toml 0x002a6f9c, EXACT, "minizip (zlib
   1.2.11)"). Signature here is the zip.c twin bound form (int +
   unsigned long tab). The ZipImpl.cpp C++ twin
   _ZL12decrypt_bytePmPKj demangles to decrypt_byte(unsigned long*,
   unsigned int const*) -- Pm/PKj, not unsigned char -- and both
   C twins are byte-identical (50B, verified), so no distinct
   unsigned-char form exists to fix to. */

typedef unsigned long uLong;
typedef uint64_t ZPOS64_T;
typedef void *unzFile;

/* .rodata global (.symtab: unz_copyright @0x6154d4, 81B, sec 15). */
const char unz_copyright[] = " unzip 1.01 Copyright 1998-2004 Gilles Vollant - http://www.winimage.com/zLibDll";
_Static_assert(sizeof(unz_copyright) == 81, "unz_copyright 81B .rodata (sec 15)");

#define UNZ_OK (0)
#define UNZ_END_OF_LIST_OF_FILE (-100)
#define UNZ_PARAMERROR (-102)
#define UNZ_CRCERROR (-105)
#define UNZ_END_OF_FILE (-103)

typedef struct tm_unz_s {
    unsigned int tm_sec;
    unsigned int tm_min;
    unsigned int tm_hour;
    unsigned int tm_mday;
    unsigned int tm_mon;
    unsigned int tm_year;
} tm_unz;

/* Offset pins (ARM32, cf. zip.c twin): guards emit no code. */
_Static_assert(sizeof(tm_unz) == 0x18, "tm_unz size");

typedef struct unz_global_info64_s {
    ZPOS64_T number_entry;
    uLong size_comment;
} unz_global_info64;

typedef struct unz_global_info_s {
    uLong number_entry;
    uLong size_comment;
} unz_global_info;

typedef struct unz64_file_pos_s {
    ZPOS64_T pos_in_zip_directory;
    ZPOS64_T num_of_file;
} unz64_file_pos;

/* z_stream shape per inflate.c twin (EXACT): next_in +0x00,
   avail_in +0x04, total_in +0x08, next_out +0x0c, avail_out +0x10,
   total_out +0x14, msg +0x18, state +0x1c, zalloc +0x20,
   zfree +0x24, opaque +0x28, data_type +0x2c, adler +0x30,
   reserved +0x34 (sizeof 0x38). */
typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef void *voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);
struct inflate_state;
typedef struct z_stream_s {
    const Bytef *next_in; /* +0x00 */
    uInt avail_in; /* +0x04 */
    uLong total_in; /* +0x08 */
    Bytef *next_out; /* +0x0c */
    uInt avail_out; /* +0x10 */
    uLong total_out; /* +0x14 */
    const char *msg; /* +0x18 */
    struct inflate_state *state; /* +0x1c */
    alloc_func zalloc; /* +0x20 */
    free_func zfree; /* +0x24 */
    voidpf opaque; /* +0x28 */
    int data_type; /* +0x2c */
    uLong adler; /* +0x30 */
    uLong reserved; /* +0x34 */
} z_stream;

/* Upstream minizip 1.01 filefunc64 signatures (zip.c/ioapi.c twin
   layouts; call_zopen64 @0x002acfe0 passes opaque/path/mode,
   getByte passes opaque/stream/buf/size + testerror
   opaque/stream). Typed slots; offsets unchanged (all 4B slots). */
typedef void *(*unz_open_file_func)(void *opaque, const char *filename, int mode);
typedef unsigned long (*unz_read_file_func)(void *opaque, void *stream, void *buf, unsigned long size);
typedef unsigned long (*unz_write_file_func)(void *opaque, void *stream, const void *buf, unsigned long size);
typedef ZPOS64_T (*unz_tell_file_func)(void *opaque, void *stream);
typedef long (*unz_seek_file_func)(void *opaque, void *stream, ZPOS64_T offset, int origin);
typedef int (*unz_close_file_func)(void *opaque, void *stream);
typedef int (*unz_testerror_file_func)(void *opaque, void *stream);
typedef struct {
    unz_open_file_func zopen64_file;   /* +0x00 */
    unz_read_file_func zread_file;     /* +0x04 */
    unz_write_file_func zwrite_file;   /* +0x08 */
    unz_tell_file_func ztell64_file;   /* +0x0c */
    unz_seek_file_func zseek64_file;   /* +0x10 */
    unz_close_file_func zclose_file;   /* +0x14 */
    unz_testerror_file_func zerror_file; /* +0x18 */
    void *opaque;                      /* +0x1c */
} unz_filefunc64_def;

/* 32-bit compat slots: typed per ioapi.c sibling (canonical
   zlib_filefunc_def shapes): call_zopen64 @0x002acfe0 calls
   zopen32 (const char*), call_zseek64 @0x002ad020 calls zseek32
   (unsigned long offset), call_ztell64 @0x002ad088 calls ztell32
   (long); fill_.._from_filefunc32 @0x002ad0e4 copies them from the
   32-bit def. Same 4B slots/offsets as void*; no use in this TU
   beyond unz64local_getByte's zread/zerror dereference. */
typedef void *(*unz_open32_file_func)(void *opaque, const char *filename, int mode);
typedef long (*unz_tell32_file_func)(void *opaque, void *stream);
typedef long (*unz_seek32_file_func)(void *opaque, void *stream, unsigned long offset, int origin);
typedef struct {
    unz_filefunc64_def zfile_func64;
    unz_open32_file_func zopen32_file;
    unz_tell32_file_func ztell32_file;
    unz_seek32_file_func zseek32_file;
} unz_filefunc64_32_def;

/* 32-bit filefunc def (ioapi.c/zip.c twin zlib_filefunc_def):
   second arg of fill_zlib_filefunc64_32_def_from_filefunc32
   (@0x002ad0e4). Typed here (was void*); same 8x4B slots. */
typedef struct unz_filefunc32_def_s {
    unz_open32_file_func zopen_file;
    unz_read_file_func zread_file;
    unz_write_file_func zwrite_file;
    unz_tell32_file_func ztell_file;
    unz_seek32_file_func zseek_file;
    unz_close_file_func zclose_file;
    unz_testerror_file_func zerror_file;
    void *opaque;
} unz_filefunc32_def;

/* file_in_zip64_read_info (sizeof 0xd0: malloc(0xd0) in
   unzOpenCurrentFile3 0x002a90b8). Offset evidence (same FILE
   block, pfile base = malloc result): read_buffer +0x00
   (malloc(0x4000) stored 0x002a90dc, freed in unzCloseCurrentFile,
   null-checked in unzReadCurrentFile); stream at +0x04
   (inflateInit2_ arg pfile+4 at 0x002a9240, inflate arg pfile+4 at
   0x002a97d4, unztell loads stream.total_out at +0x18);
   pos_in_zipfile +0x40 (unzGetCurrentFileZStreamPos64 sum, strd
   in unzOpenCurrentFile3 0x002a92a6); inflate_init +0x48 (zeroed
   0x002a9122, set 8 on inflateInit2_ success 0x002a9260, gated
   cmp #8 before inflateEnd in unzCloseCurrentFile);
   compressed_size +0x50 (strd from coherency out-param
   0x002a90e4); total_out_64 +0x68 (unztell64 ldrd, += read in
   unzReadCurrentFile); crc32 +0x70 (crc32() result stored
   0x002a9752, init loaded 0x002a9740); rest_read_compressed +0x78
   (ldrd/strd -= read in unzReadCurrentFile); zfile_func +0x88
   (44B ldm/stm copy from unz64_s+0x00 in unzOpenCurrentFile3
   0x002a91d4..0x002a91e0, zread_file at +0x8c); filestream +0xb4
   (stored from unz64_s+0x30 at 0x002a91c6); compression_method
   +0xb8 (stored from cur_file_info+0x0c at 0x002a91bc, cmp 12/0
   in unzReadCurrentFile); byte_before_the_zipfile +0xc0 (strd
   from unz64_s+0x48 at 0x002a91ec); raw +0xc8 (arg stored
   0x002a9100, set 1 for bzip2-without-password 0x002a920a).
   Spans with no naming evidence stay reserved. */
typedef struct file_in_zip64_read_info_s {
    Bytef *read_buffer; /* +0x00 */
    z_stream stream; /* +0x04 (0x38); +0x3c..0x3f implicit ABI pad */
    ZPOS64_T pos_in_zipfile; /* +0x40 */
    int inflate_init; /* +0x48; +0x4c..0x4f implicit ABI pad */
    ZPOS64_T compressed_size; /* +0x50 */
    uLong size_extrafield_local; /* +0x58 */
    ZPOS64_T offset_extrafield_local; /* +0x60 */
    ZPOS64_T total_out_64; /* +0x68 */
    uLong crc32; /* +0x70 running crc */
    uLong crc32_expected; /* +0x74 expected crc copied from cur_file_info.crc at unzOpenCurrentFile3 */
    ZPOS64_T rest_read_compressed; /* +0x78 */
    ZPOS64_T rest_read_uncompressed; /* +0x80 */
    unz_filefunc64_32_def zfile_func; /* +0x88 (0x2c) */
    void *filestream; /* +0xb4 */
    int compression_method; /* +0xb8; +0xbc..0xbf implicit ABI pad */
    ZPOS64_T byte_before_the_zipfile; /* +0xc0 */
    int raw; /* +0xc8 */
} file_in_zip64_read_info_s;

_Static_assert(sizeof(file_in_zip64_read_info_s) == 0xd0, "file_in_zip64_read_info_s size");
_Static_assert(offsetof(file_in_zip64_read_info_s, stream) == 0x04, "stream +0x04");
_Static_assert(offsetof(file_in_zip64_read_info_s, pos_in_zipfile) == 0x40, "pos_in_zipfile +0x40");
_Static_assert(offsetof(file_in_zip64_read_info_s, inflate_init) == 0x48, "inflate_init +0x48");
_Static_assert(offsetof(file_in_zip64_read_info_s, compressed_size) == 0x50, "compressed_size +0x50");
_Static_assert(offsetof(file_in_zip64_read_info_s, total_out_64) == 0x68, "total_out_64 +0x68");
_Static_assert(offsetof(file_in_zip64_read_info_s, size_extrafield_local) == 0x58, "size_extrafield_local +0x58");
_Static_assert(offsetof(file_in_zip64_read_info_s, offset_extrafield_local) == 0x60, "offset_extrafield_local +0x60");
_Static_assert(offsetof(file_in_zip64_read_info_s, crc32) == 0x70, "crc32 +0x70");
_Static_assert(offsetof(file_in_zip64_read_info_s, rest_read_compressed) == 0x78, "rest_read_compressed +0x78");
_Static_assert(offsetof(file_in_zip64_read_info_s, zfile_func) == 0x88, "zfile_func +0x88");
_Static_assert(offsetof(file_in_zip64_read_info_s, filestream) == 0xb4, "filestream +0xb4");
_Static_assert(offsetof(file_in_zip64_read_info_s, compression_method) == 0xb8, "compression_method +0xb8");
_Static_assert(offsetof(file_in_zip64_read_info_s, byte_before_the_zipfile) == 0xc0, "byte_before_the_zipfile +0xc0");
_Static_assert(offsetof(file_in_zip64_read_info_s, raw) == 0xc8, "raw +0xc8");

/* unz_file_info64: embedded cur_file_info at unz64_s +0x80.
   Offset evidence (same FILE block): unzSetOffset64 (0x002a9c38)
   add.w #128 / #216 passes +0x80 (cur_file_info) and +0xd8
   (cur_file_info_internal) to unz64local_GetCurrentFileInfoInternal
   (0x002a8164), which memcpy's 0x58B to the first out-param;
   unzGoToNextFile (0x002a89f0) at 0x002a8a56 loads uLong words at
   +0xa8/+0xac/+0xb0, adds 46, adds pos_in_central_dir (+0x58) and
   stores back to +0x58 -- i.e. size_filename/size_extrafield/
   size_comment (central-header fixed part 46 + the three sizes),
   matching the canonical zip.c twin layout (sizeof 0x58). The
   former central_dir_offset ZPOS64 at +0xa8 overlapped
   central_dir_size at +0xac; replaced by this embedded type.
   Head/tail field names follow the central-header parse order in
   unz64local_GetCurrentFileInfoInternal (stack copy, same layout):
   getShort x4 at +0x00/+0x04/+0x08/+0x0c, getLong (dos_date) at
   +0x10, getLong (crc) at +0x14, strd (compressed_size) at +0x18,
   strd (uncompressed_size) at +0x20, getShort sizes/disk/internal
   at +0x28..+0x38, getLong (external_fa) at +0x3c,
   DosDateToTmuDate out tm_unz at +0x40. */
typedef struct unz_file_info64_s {
    uInt version_made_by; /* +0x00 */
    uInt version_needed; /* +0x04 */
    uInt flag_bits; /* +0x08 */
    uInt compression_method; /* +0x0c */
    uInt dos_date; /* +0x10 */
    uLong crc; /* +0x14 */
    ZPOS64_T compressed_size; /* +0x18 */
    ZPOS64_T uncompressed_size; /* +0x20 */
    uLong size_filename; /* +0x28 (abs +0xa8) */
    uLong size_extrafield; /* +0x2c (abs +0xac) */
    uLong size_comment; /* +0x30 (abs +0xb0) */
    uInt disk_number_start; /* +0x34 */
    uInt internal_fa; /* +0x38 */
    uLong external_fa; /* +0x3c */
    tm_unz modified_date; /* +0x40 (0x18) */
} unz_file_info64;

_Static_assert(sizeof(unz_file_info64) == 0x58, "unz_file_info64 size");
_Static_assert(offsetof(unz_file_info64, crc) == 0x14, "crc +0x14");
_Static_assert(offsetof(unz_file_info64, compressed_size) == 0x18, "compressed_size +0x18");
_Static_assert(offsetof(unz_file_info64, uncompressed_size) == 0x20, "uncompressed_size +0x20");
_Static_assert(offsetof(unz_file_info64, size_filename) == 0x28, "size_filename +0x28");
_Static_assert(offsetof(unz_file_info64, size_extrafield) == 0x2c, "size_extrafield +0x2c");
_Static_assert(offsetof(unz_file_info64, size_comment) == 0x30, "size_comment +0x30");
_Static_assert(offsetof(unz_file_info64, modified_date) == 0x40, "modified_date +0x40");

/* unz64_s (sizeof 0x100: malloc(0x100) in unzOpenInternal
   0x002a7eb6). Evidence (same FILE block): zfile_func64 +0x00
   (0x2c copied in unzOpenInternal 0x002a79e6..0x002a79f2,
   zclose_file at +0x14 / opaque at +0x1c in unzClose);
   is64bitOpenFunction +0x2c (arg stored 0x002a79fe);
   filestream +0x30 (zopen64 result stored 0x002a7a16, passed as
   stream arg throughout); gi at +0x38 (unzGetGlobalInfo64 ldmia
   16B at +0x38); byte_before_the_zipfile +0x48 (strd computed in
   unzOpenInternal 0x002a7e8e, seek base added to pos_in_central_dir
   in unz64local_GetCurrentFileInfoInternal / coherency check);
   num_file +0x50 / pos_in_central_dir +0x58 (unzGetFilePos64),
   current_file_ok +0x60; central_pos +0x68 / size_central_dir
   +0x70 / offset_central_dir +0x78 (strd stores in
   unzOpenInternal 0x002a7db0/0x002a7de4/0x002a7e9e; canonical
   upstream unz64_s names, cf. zip.c twin);
   cur_file_info +0x80 (0x58; see unz_file_info64);
   cur_file_info_internal at +0xd8 (unzSetOffset64 0x002a9c72,
   unzGoToNextFile 0x002a8a96; upstream
   unz_file_info64_internal {ZPOS64_T offset_curfile}, 0x08 --
   only its first 8B precede pfile_in_zip_read in this binary);
   pfile_in_zip_read at +0xe0 (unzClose ldr [this,#224]);
   encrypted +0xe4 (zeroed in unzOpenInternal 0x002a7eb2, set 1
   after crypt-header read in unzOpenCurrentFile3 0x002a93c8,
   checked per-block in unzReadCurrentFile; upstream name,
   formerly is_started); isZip64 at +0xe8
   (unzOpenInternal str.w [this,#232]; upstream name, formerly
   isOpen); keys +0xec and
   pcrc_32_tab +0xf8 (init_keys(&keys, get_crc_table()) at
   0x002a92d6 with tab stored at +0xf8; decrypt_byte/update_keys
   called with &keys + tab in unzOpenCurrentFile3 /
   unzReadCurrentFile). */
typedef struct unz_file_info64_internal_s {
    ZPOS64_T offset_curfile; /* +0xd8 in unz64_s (upstream unz_file_info64_internal, 0x08) */
} unz_file_info64_internal;

typedef struct unz64_s {
    unz_filefunc64_32_def zfile_func64; /* +0x00 (0x2c) */
    int is64bitOpenFunction; /* +0x2c */
    void *filestream; /* +0x30; +0x34..0x37 implicit ABI pad */
    unz_global_info64 gi; /* +0x38: number_entry (8B), +0x40: size_comment (4B) */
    ZPOS64_T byte_before_the_zipfile; /* +0x48 */
    ZPOS64_T num_file; /* +0x50 */
    ZPOS64_T pos_in_central_dir; /* +0x58 */
    ZPOS64_T current_file_ok; /* +0x60 */
    ZPOS64_T central_pos; /* +0x68 (upstream unz64_s, cf. zip.c twin) */
    ZPOS64_T size_central_dir; /* +0x70 (upstream unz64_s, cf. zip.c twin) */
    ZPOS64_T offset_central_dir; /* +0x78 (upstream unz64_s, cf. zip.c twin) */
    unz_file_info64 cur_file_info; /* +0x80 (0x58) */
    unz_file_info64_internal cur_file_info_internal; /* +0xd8 (0x08) */
    file_in_zip64_read_info_s *pfile_in_zip_read; /* +0xe0 */
    int encrypted; /* +0xe4 (upstream unz64_s) */
    int isZip64; /* +0xe8 (upstream unz64_s) */
    unsigned long keys[3]; /* +0xec */
    const unsigned long *pcrc_32_tab; /* +0xf8 */
} unz64_s;

_Static_assert(sizeof(unz64_s) == 0x100, "unz64_s size (0x100 stock alloc; tail-padded to 8-align)");
_Static_assert(offsetof(unz64_s, zfile_func64) == 0x00, "zfile_func64 +0x00");
_Static_assert(offsetof(unz64_s, is64bitOpenFunction) == 0x2c, "is64bitOpenFunction +0x2c");
_Static_assert(offsetof(unz64_s, filestream) == 0x30, "filestream +0x30");
_Static_assert(offsetof(unz64_s, gi) == 0x38, "gi +0x38");
_Static_assert(offsetof(unz64_s, byte_before_the_zipfile) == 0x48, "byte_before_the_zipfile +0x48");
_Static_assert(offsetof(unz64_s, num_file) == 0x50, "num_file +0x50");
_Static_assert(offsetof(unz64_s, pos_in_central_dir) == 0x58, "pos_in_central_dir +0x58");
_Static_assert(offsetof(unz64_s, current_file_ok) == 0x60, "current_file_ok +0x60");
_Static_assert(offsetof(unz64_s, cur_file_info) == 0x80, "cur_file_info +0x80");
_Static_assert(offsetof(unz64_s, cur_file_info_internal) == 0xd8, "cur_file_info_internal +0xd8");
_Static_assert(offsetof(unz64_s, central_pos) == 0x68, "central_pos +0x68");
_Static_assert(offsetof(unz64_s, size_central_dir) == 0x70, "size_central_dir +0x70");
_Static_assert(offsetof(unz64_s, offset_central_dir) == 0x78, "offset_central_dir +0x78");
_Static_assert(offsetof(unz64_s, pfile_in_zip_read) == 0xe0, "pfile_in_zip_read +0xe0");
_Static_assert(offsetof(unz64_s, encrypted) == 0xe4, "encrypted +0xe4");
_Static_assert(offsetof(unz64_s, isZip64) == 0xe8, "isZip64 +0xe8");
_Static_assert(offsetof(unz64_s, keys) == 0xec, "keys +0xec");
_Static_assert(offsetof(unz64_s, pcrc_32_tab) == 0xf8, "pcrc_32_tab +0xf8");

/* 32-bit file-info / file-pos shapes (canonical upstream unzip.h;
   offsets from unzGetCurrentFileInfo / unzGetFilePos conversions). */
typedef struct unz_file_info_s {
    uInt version_made_by; /* +0x00 */
    uInt version_needed; /* +0x04 */
    uInt flag_bits; /* +0x08 */
    uInt compression_method; /* +0x0c */
    uInt dos_date; /* +0x10 */
    uLong crc; /* +0x14 */
    uLong compressed_size; /* +0x18 */
    uLong uncompressed_size; /* +0x1c */
    uLong size_filename; /* +0x20 */
    uLong size_extrafield; /* +0x24 */
    uLong size_comment; /* +0x28 */
    uInt disk_number_start; /* +0x2c */
    uInt internal_fa; /* +0x30 */
    uLong external_fa; /* +0x34 */
    tm_unz modified_date; /* +0x38 (0x18) */
} unz_file_info;

_Static_assert(sizeof(unz_file_info) == 0x50, "unz_file_info size");
_Static_assert(offsetof(unz_file_info, compressed_size) == 0x18, "compressed_size +0x18");
_Static_assert(offsetof(unz_file_info, modified_date) == 0x38, "modified_date +0x38");

typedef struct unz64_file_pos32_s {
    unsigned long pos_in_zip_directory;
    unsigned long num_of_file;
} unz64_file_pos32;

/* External helpers bound elsewhere (ioapi.c / inflate.c / libc). */
extern long call_zseek64(const unz_filefunc64_32_def *pfilefunc, void *filestream, ZPOS64_T offset, int origin);
extern ZPOS64_T call_ztell64(const unz_filefunc64_32_def *pfilefunc, void *filestream);
extern void *malloc(unsigned long size);
extern int inflateEnd(z_stream *strm);
extern void free(void *ptr);
extern int strcmp(const char *s1, const char *s2);
extern int unzCloseCurrentFile(unzFile file);
/* .symtab LOCAL @0x002a8164 (1804B, sec 13, unzip.c FILE) but
   non-static here: static shrinks callers 4B (RELOC->NEAR_MATCHING,
   verified); rebrew RELOC rows for callers need the external-call
   form. Binding mismatch documented, not "fixed" to static. */
int unz64local_GetCurrentFileInfoInternal(unzFile file, unz_file_info64 *pfile_info64, unz_file_info64_internal *pfile_info64_internal, char *szFileName, unsigned long fileNameBufferSize, void *extraField, unsigned long extraFieldBufferSize, char *szComment, unsigned long commentBufferSize);
extern int unzGoToFilePos64(unzFile file, unz64_file_pos *file_pos);
extern unsigned long strlen(const char *s);
extern void *memcpy(void *dest, const void *src, unsigned long n);
/* ioapi.c def @0x002acfe0: (pfilefunc, const void *filename, mode);
   zopen64 slot takes const void*, zopen32 slot takes const char*
   (cast inside callee). Was const char* here. */
extern void *call_zopen64(const unz_filefunc64_32_def *pfilefunc, const void *filename, int mode);
/* ioapi.c def @0x002ad0e4: (p_filefunc64_32, const zlib_filefunc_def*).
   Typed via unz_filefunc32_def (was void*). */
extern void fill_zlib_filefunc64_32_def_from_filefunc32(unz_filefunc64_32_def *p_filefunc64_32, const unz_filefunc32_def *p_filefunc32);
/* unz64local_SearchCentralDir{,64} @0x002a74d0/0x002a769c are
   .symtab LOCAL (460B/752B, sec 13); bodies below (zip.c twins
   zip64local_SearchCentralDir{,64} with PK0506/PK0607 signatures). */
/* ioapi.c def @0x002ad438: fills unz_filefunc64_def (32B) with the
   fopen64 callbacks; called by unzOpenInternal on the NULL-def path. */
extern void fill_fopen64_filefunc(unz_filefunc64_def *p_filefunc64_32);
extern int unzGoToFirstFile(unzFile file);
/* lib_batch8 def @0x002a3548: const uint32_t *get_crc_table(void)
   over crc_table @0x61286c (8192B OBJECT LOCAL, sec 15 .rodata).
   uint32_t == unsigned int == unsigned long on ARM32 (4B); const
   restored (was unsigned long*). Matches pcrc_32_tab element type
   at call sites via implicit const-drop-free conversion below. */
extern const unsigned int *get_crc_table(void);
extern int inflateInit2_(z_stream *strm, int windowBits, const char *version, int stream_size);
extern unsigned long crc32(unsigned long crc, const unsigned char *buf, unsigned int len);
extern int inflate(z_stream *strm, int flush);
// Upstream minizip locals; defined below.
#define UNZ_BADZIPFILE (-103)

/* Stock FILE-local helpers below are LOCAL in .symtab (sec 13, unzip.c FILE block); static matches.
   Exception: getShort/getLong/getLong64/DosDateToTmuDate defined non-static so callers in
   GetCurrentFileInfoInternal/CheckCurrentFileCoherencyHeader emit R_ARM_THM_CALL relocs
   (rebrew RELOC) instead of intra-TU bl offsets; own bodies stay EXACT. GLOBAL funcs external. */
// ADDRESS: FIRMWAREEXE 0x002a6fd0
// SYMBOL: update_keys
static int update_keys(unsigned long *pkeys, const unsigned long *pcrc_32_tab, int c)
{
    (*(pkeys + 0)) = (*(pcrc_32_tab + (((int)(*(pkeys + 0)) ^ c) & 0xff))) ^ ((*(pkeys + 0)) >> 8);
    (*(pkeys + 1)) += (*(pkeys + 0)) & 0xff;
    (*(pkeys + 1)) = (*(pkeys + 1)) * 134775813L + 1;
    {
        register int keyshift = (int)((*(pkeys + 1)) >> 24);
        (*(pkeys + 2)) = (*(pcrc_32_tab + (((int)(*(pkeys + 2)) ^ keyshift) & 0xff))) ^ ((*(pkeys + 2)) >> 8);
    }
    return c;
}

// ADDRESS: FIRMWAREEXE 0x002a7064
// SYMBOL: init_keys
static void init_keys(const char *password, unsigned long *keys, const unsigned long *pcrc_32_tab)
{
    keys[0] = 0x12345678UL;
    keys[1] = 0x23456789UL;
    keys[2] = 0x34567890UL;
    while (*password) {
        update_keys(keys, pcrc_32_tab, (unsigned char)*password);
        password++;
    }
}

// ADDRESS: FIRMWAREEXE 0x002a70c0
// SYMBOL: unz64local_getByte
static int unz64local_getByte(const unz_filefunc64_32_def *pzlib_filefunc_def, void *filestream, int *pi)
{
    unsigned char c;
    int err = (int)(*(pzlib_filefunc_def->zfile_func64.zread_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream, &c, 1);
    if (err == 1) {
        *pi = (int)c;
        return 0;
    } else {
        if ((*(pzlib_filefunc_def->zfile_func64.zerror_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream))
            return -1;
        else
            return 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x002a7118
// SYMBOL: unz64local_getShort
int unz64local_getShort(const unz_filefunc64_32_def *pzlib_filefunc_def, void *filestream, unsigned long *pX)
{
    unsigned long x;
    int i = 0;
    int err;
    err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = (unsigned long)i;
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((unsigned long)i) << 8);
    if (err == 0)
        *pX = x;
    else
        *pX = 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a717c
// SYMBOL: unz64local_getLong
int unz64local_getLong(const unz_filefunc64_32_def *pzlib_filefunc_def, void *filestream, unsigned long *pX)
{
    unsigned long x;
    int i = 0;
    int err;
    err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = (unsigned long)i;
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((unsigned long)i) << 8);
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((unsigned long)i) << 16);
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((unsigned long)i) << 24;
    if (err == 0)
        *pX = x;
    else
        *pX = 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a7220
// SYMBOL: unz64local_getLong64
int unz64local_getLong64(const unz_filefunc64_32_def *pzlib_filefunc_def, void *filestream, ZPOS64_T *pX)
{
    ZPOS64_T x;
    int i = 0;
    int err;
    err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = (ZPOS64_T)i;
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((ZPOS64_T)i) << 8);
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((ZPOS64_T)i) << 16);
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((ZPOS64_T)i) << 24);
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((ZPOS64_T)i) << 32);
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((ZPOS64_T)i) << 40);
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((ZPOS64_T)i) << 48);
    if (err == 0)
        err = unz64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = x | (((ZPOS64_T)i) << 56);
    if (err == 0)
        *pX = x;
    else
        *pX = 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a740c
// SYMBOL: strcmpcasenosensitive_internal
static int strcmpcasenosensitive_internal(const char *fileName1, const char *fileName2)
{
    for (;;) {
        char c1 = *(fileName1++);
        char c2 = *(fileName2++);
        if ((c1 >= 'a') && (c1 <= 'z'))
            c1 -= 0x20;
        if ((c2 >= 'a') && (c2 <= 'z'))
            c2 -= 0x20;
        if (c1 == '\0')
            return ((c2 == '\0') ? 0 : -1);
        if (c2 == '\0')
            return 1;
        if (c1 < c2)
            return -1;
        if (c1 > c2)
            return 1;
    }
}

// ADDRESS: FIRMWAREEXE 0x002a7494
// SYMBOL: unzStringFileNameCompare
int unzStringFileNameCompare(const char *fileName1, const char *fileName2, int iCaseSensitivity)
{
    if (iCaseSensitivity == 0)
        iCaseSensitivity = 1;
    if (iCaseSensitivity == 1)
        return strcmp(fileName1, fileName2);
    return strcmpcasenosensitive_internal(fileName1, fileName2);
}

#define UNZ_BUFREADCOMMENT (0x400)
#define UNZ_ZSEEK_END (2)
#define UNZ_ZSEEK_SET (0)

// ADDRESS: FIRMWAREEXE 0x002a74d0
// SYMBOL: unz64local_SearchCentralDir
static ZPOS64_T unz64local_SearchCentralDir(const unz_filefunc64_32_def *pzlib_filefunc_def, void *filestream)
{
    unsigned char *buf;
    ZPOS64_T uSizeFile;
    ZPOS64_T uBackRead;
    ZPOS64_T uMaxBack = 0xffff;
    ZPOS64_T uPosFound = 0;
    if (call_zseek64(pzlib_filefunc_def, filestream, 0, UNZ_ZSEEK_END) != 0)
        return 0;
    uSizeFile = call_ztell64(pzlib_filefunc_def, filestream);
    if (uMaxBack > uSizeFile)
        uMaxBack = uSizeFile;
    buf = (unsigned char *)malloc((UNZ_BUFREADCOMMENT + 4) * sizeof(unsigned char));
    if (buf == NULL)
        return 0;
    uBackRead = 4;
    while (uBackRead < uMaxBack) {
        unsigned long uReadSize;
        ZPOS64_T uReadPos;
        int i;
        if (uBackRead + UNZ_BUFREADCOMMENT > uMaxBack)
            uBackRead = uMaxBack;
        else
            uBackRead += UNZ_BUFREADCOMMENT;
        uReadPos = uSizeFile - uBackRead;
        uReadSize = ((UNZ_BUFREADCOMMENT + 4) < (uSizeFile - uReadPos)) ? (UNZ_BUFREADCOMMENT + 4) : (unsigned long)(uSizeFile - uReadPos);
        if (call_zseek64(pzlib_filefunc_def, filestream, uReadPos, UNZ_ZSEEK_SET) != 0)
            break;
        if ((*(pzlib_filefunc_def->zfile_func64.zread_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream, buf, uReadSize) != uReadSize)
            break;
        for (i = (int)uReadSize - 3; (i--) > 0;) {
            if ((buf[i] == 0x50) && (buf[i + 1] == 0x4b) && (buf[i + 2] == 0x05) && (buf[i + 3] == 0x06)) {
                uPosFound = uReadPos + i;
                break;
            }
        }
        if (uPosFound != 0)
            break;
    }
    if (buf) free(buf);
    return uPosFound;
}

// ADDRESS: FIRMWAREEXE 0x002a769c
// SYMBOL: unz64local_SearchCentralDir64
static ZPOS64_T unz64local_SearchCentralDir64(const unz_filefunc64_32_def *pzlib_filefunc_def, void *filestream)
{
    unsigned char *buf;
    ZPOS64_T uSizeFile;
    ZPOS64_T uBackRead;
    ZPOS64_T uMaxBack = 0xffff;
    ZPOS64_T uPosFound = 0;
    unsigned long uL;
    ZPOS64_T relativeOffset;
    if (call_zseek64(pzlib_filefunc_def, filestream, 0, UNZ_ZSEEK_END) != 0)
        return 0;
    uSizeFile = call_ztell64(pzlib_filefunc_def, filestream);
    if (uMaxBack > uSizeFile)
        uMaxBack = uSizeFile;
    buf = (unsigned char *)malloc((UNZ_BUFREADCOMMENT + 4) * sizeof(unsigned char));
    if (buf == NULL)
        return 0;
    uBackRead = 4;
    while (uBackRead < uMaxBack) {
        unsigned long uReadSize;
        ZPOS64_T uReadPos;
        int i;
        if (uBackRead + UNZ_BUFREADCOMMENT > uMaxBack)
            uBackRead = uMaxBack;
        else
            uBackRead += UNZ_BUFREADCOMMENT;
        uReadPos = uSizeFile - uBackRead;
        uReadSize = ((UNZ_BUFREADCOMMENT + 4) < (uSizeFile - uReadPos)) ? (UNZ_BUFREADCOMMENT + 4) : (unsigned long)(uSizeFile - uReadPos);
        if (call_zseek64(pzlib_filefunc_def, filestream, uReadPos, UNZ_ZSEEK_SET) != 0)
            break;
        if ((*(pzlib_filefunc_def->zfile_func64.zread_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream, buf, uReadSize) != uReadSize)
            break;
        for (i = (int)uReadSize - 3; (i--) > 0;) {
            if ((buf[i] == 0x50) && (buf[i + 1] == 0x4b) && (buf[i + 2] == 0x06) && (buf[i + 3] == 0x07)) {
                uPosFound = uReadPos + i;
                break;
            }
        }
        if (uPosFound != 0)
            break;
    }
    if (buf) free(buf);
    if (uPosFound == 0)
        return 0;
    if (call_zseek64(pzlib_filefunc_def, filestream, uPosFound, UNZ_ZSEEK_SET) != 0)
        return 0;
    if (unz64local_getLong(pzlib_filefunc_def, filestream, &uL) != 0)
        return 0;
    if (unz64local_getLong(pzlib_filefunc_def, filestream, &uL) != 0)
        return 0;
    if (uL != 0)
        return 0;
    if (unz64local_getLong64(pzlib_filefunc_def, filestream, &relativeOffset) != 0)
        return 0;
    if (unz64local_getLong(pzlib_filefunc_def, filestream, &uL) != 0)
        return 0;
    if (uL != 1)
        return 0;
    if (call_zseek64(pzlib_filefunc_def, filestream, relativeOffset, UNZ_ZSEEK_SET) != 0)
        return 0;
    if (unz64local_getLong(pzlib_filefunc_def, filestream, &uL) != 0)
        return 0;
    if (uL != 0x06064b50UL)
        return 0;
    return relativeOffset;
}

// unzOpenInternal body below byte-matches stock (1388B, .symtab) at
// this TU canonical -O0 flags (RELOC 1388/1388 verified via explicit
// VA+size+symbol+cflags test); no toml row carries its extent yet
// (metadata-lane registration outside this TU), so it carries no
// ADDRESS anchor (anchoring an unbound VA yields Invalid size 0 /
// SKIP; cf. global_domain_manager.cpp getDomains). Bare VA retained:
// unzOpenInternal @0x002a798c (1388B, no ADDRESS anchor). Stock is
// LOCAL `t` (upstream `local`, no callers in this TU: unzOpen wrappers
// live in zip.c/lib_batch7), so static restores the stock binding; a
// GLOBAL def would instead emit R_ARM_THM_CALL relocs at internal
// call sites if ever called here.
static unzFile unzOpenInternal(const void *path, const unz_filefunc64_32_def *pzlib_filefunc64_32_def, int is64bitOpenFunction)
{
    unz64_s s;
    ZPOS64_T central_pos;
    unsigned long uL;
    unsigned long size_central_dir;
    unsigned long offset_cd;
    ZPOS64_T size_central_dir64;
    unsigned long number_entry;
    ZPOS64_T number_entry64;
    int err = 0;

    {
        /* Register pin, not an asm block: stock keeps sz32 in r3
           (movs r3,#32; cmp r3,#32); a plain -O0 local spills to a
           new stack slot (+8B frame) and breaks the byte match. */
        register unsigned long sz32 asm("r3") = sizeof(unz_filefunc64_def);
        if (sz32 != 32)
            return NULL;
    }
    {
        s.zfile_func64.zseek32_file = NULL;
        s.zfile_func64.ztell32_file = NULL;
        if (pzlib_filefunc64_32_def == NULL)
            fill_fopen64_filefunc(&s.zfile_func64.zfile_func64);
        else
            s.zfile_func64 = *pzlib_filefunc64_32_def;
        s.is64bitOpenFunction = is64bitOpenFunction;
        s.filestream = call_zopen64(&s.zfile_func64, path, 5);
        if (s.filestream == NULL)
            return NULL;
        central_pos = unz64local_SearchCentralDir64(&s.zfile_func64, s.filestream);
        if (central_pos != 0) {
            s.isZip64 = 1;
            if (call_zseek64(&s.zfile_func64, s.filestream, central_pos, 0) != 0)
                err = -1;
            if (unz64local_getLong(&s.zfile_func64, s.filestream, &uL) != 0)
                err = -1;
            if (unz64local_getLong64(&s.zfile_func64, s.filestream, &number_entry64) != 0)
                err = -1;
            if (unz64local_getShort(&s.zfile_func64, s.filestream, &number_entry) != 0)
                err = -1;
            if (unz64local_getShort(&s.zfile_func64, s.filestream, &number_entry) != 0)
                err = -1;
            if (unz64local_getLong(&s.zfile_func64, s.filestream, &size_central_dir) != 0)
                err = -1;
            if (unz64local_getLong(&s.zfile_func64, s.filestream, &offset_cd) != 0)
                err = -1;
            if (unz64local_getLong64(&s.zfile_func64, s.filestream, &s.gi.number_entry) != 0)
                err = -1;
            if (unz64local_getLong64(&s.zfile_func64, s.filestream, &size_central_dir64) != 0)
                err = -1;
            if ((s.gi.number_entry != size_central_dir64) || (offset_cd != 0) || (size_central_dir != 0))
                err = UNZ_BADZIPFILE;
            if (unz64local_getLong64(&s.zfile_func64, s.filestream, &s.size_central_dir) != 0)
                err = -1;
            if (unz64local_getLong64(&s.zfile_func64, s.filestream, &s.offset_central_dir) != 0)
                err = -1;
            s.gi.size_comment = 0;
        }
        else {
            central_pos = unz64local_SearchCentralDir(&s.zfile_func64, s.filestream);
            if (central_pos == 0)
                err = -1;
            s.isZip64 = 0;
            if (call_zseek64(&s.zfile_func64, s.filestream, central_pos, 0) != 0)
                err = -1;
            if (unz64local_getLong(&s.zfile_func64, s.filestream, &uL) != 0)
                err = -1;
            if (unz64local_getShort(&s.zfile_func64, s.filestream, &size_central_dir) != 0)
                err = -1;
            if (unz64local_getShort(&s.zfile_func64, s.filestream, &offset_cd) != 0)
                err = -1;
            if (unz64local_getShort(&s.zfile_func64, s.filestream, &uL) != 0)
                err = -1;
            s.gi.number_entry = uL;
            if (unz64local_getShort(&s.zfile_func64, s.filestream, &uL) != 0)
                err = -1;
            size_central_dir64 = uL;
            if ((s.gi.number_entry != size_central_dir64) || (offset_cd != 0) || (size_central_dir != 0))
                err = UNZ_BADZIPFILE;
            if (unz64local_getLong(&s.zfile_func64, s.filestream, &uL) != 0)
                err = -1;
            s.size_central_dir = uL;
            if (unz64local_getLong(&s.zfile_func64, s.filestream, &uL) != 0)
                err = -1;
            s.offset_central_dir = uL;
            if (unz64local_getShort(&s.zfile_func64, s.filestream, &s.gi.size_comment) != 0)
                err = -1;
        }
        if ((s.offset_central_dir + s.size_central_dir) > central_pos) {
            if (err == 0)
                err = UNZ_BADZIPFILE;
        }
        if (err != 0) {
            (*(s.zfile_func64.zfile_func64.zclose_file))(s.zfile_func64.zfile_func64.opaque, s.filestream);
            return NULL;
        }
        s.byte_before_the_zipfile = central_pos - (s.offset_central_dir + s.size_central_dir);
        s.central_pos = central_pos;
        s.pfile_in_zip_read = NULL;
        s.encrypted = 0;
        unz64_s *s_alloc = (unz64_s *)malloc(sizeof(unz64_s));
        if (s_alloc != NULL) {
            *s_alloc = s;
            unzGoToFirstFile((unzFile)s_alloc);
        }
        return (unzFile)s_alloc;
    }
}

// ADDRESS: FIRMWAREEXE 0x002a7fc8
// SYMBOL: unzClose
int unzClose(unzFile file)
{
    unz64_s *s;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    if (s->pfile_in_zip_read != NULL)
        unzCloseCurrentFile(file);
    (*(s->zfile_func64.zfile_func64.zclose_file))(s->zfile_func64.zfile_func64.opaque, s->filestream);
    if (s != NULL)
        free(s);
    return UNZ_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a8018
// SYMBOL: unzGetGlobalInfo64
int unzGetGlobalInfo64(unzFile file, unz_global_info64 *pglobal_info)
{
    unz64_s *s;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    *pglobal_info = s->gi;
    return UNZ_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a804c
// SYMBOL: unzGetGlobalInfo
int unzGetGlobalInfo(unzFile file, unz_global_info *pglobal_info32)
{
    unz64_s *s;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    pglobal_info32->number_entry = (uLong)s->gi.number_entry;
    pglobal_info32->size_comment = s->gi.size_comment;
    return UNZ_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a8088
// SYMBOL: unz64local_DosDateToTmuDate
void unz64local_DosDateToTmuDate(ZPOS64_T ulDosDate, tm_unz *ptm)
{
    ZPOS64_T uDate;
    uDate = (ZPOS64_T)(ulDosDate >> 16);
    ptm->tm_mday = (unsigned int)(uDate & 0x1f);
    ptm->tm_mon = (unsigned int)((((uDate) & 0x1E0) / 0x20) - 1);
    ptm->tm_year = (unsigned int)(((uDate & 0x0FE00) / 0x0200) + 1980);

    ptm->tm_hour = (unsigned int)((ulDosDate & 0xF800) / 0x800);
    ptm->tm_min = (unsigned int)((ulDosDate & 0x7E0) / 0x20);
    ptm->tm_sec = (unsigned int)(2 * (ulDosDate & 0x1f));
}

// ADDRESS: FIRMWAREEXE 0x002a8164
// SYMBOL: unz64local_GetCurrentFileInfoInternal
int unz64local_GetCurrentFileInfoInternal(unzFile file, unz_file_info64 *pfile_info64, unz_file_info64_internal *pfile_info64_internal, char *szFileName, unsigned long fileNameBufferSize, void *extraField, unsigned long extraFieldBufferSize, char *szComment, unsigned long commentBufferSize)
{
    int err = 0;
    long read_size = 0;
    unsigned long filename_read_size;
    ZPOS64_T extra_read_size;
    unsigned long offset_central_dir;
    unsigned long comment_read_size;
    unz64_s *s;
    unz_file_info64 file_info64;
    unz_file_info64_internal file_info64_internal;
    unsigned long sig;
    unsigned long tmp;
    unsigned long tag;
    unsigned long size;
    unsigned long disk_number_tmp;

    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;

    if (call_zseek64(&s->zfile_func64, s->filestream, s->pos_in_central_dir + s->byte_before_the_zipfile, 0) != 0)
        err = -1;

    if (err == 0) {
        if (unz64local_getLong(&s->zfile_func64, s->filestream, &sig) != 0)
            err = -1;
        else if (sig != 0x02014b50)
            err = UNZ_BADZIPFILE;
    }

    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.version_made_by) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.version_needed) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.flag_bits) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.compression_method) != 0)
        err = -1;
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &file_info64.dos_date) != 0)
        err = -1;
    unz64local_DosDateToTmuDate(file_info64.dos_date, &file_info64.modified_date);
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &file_info64.crc) != 0)
        err = -1;
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    file_info64.compressed_size = tmp;
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    file_info64.uncompressed_size = tmp;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.size_filename) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.size_extrafield) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.size_comment) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.disk_number_start) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &file_info64.internal_fa) != 0)
        err = -1;
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &file_info64.external_fa) != 0)
        err = -1;
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    file_info64_internal.offset_curfile = tmp;

    read_size = file_info64.size_filename + read_size;

    if ((err == 0) && (szFileName != NULL)) {
        if (file_info64.size_filename < fileNameBufferSize) {
            szFileName[file_info64.size_filename] = 0;
            filename_read_size = file_info64.size_filename;
        }
        else
            filename_read_size = fileNameBufferSize;

        if ((file_info64.size_filename != 0) && (fileNameBufferSize != 0)) {
            if (s->zfile_func64.zfile_func64.zread_file(s->zfile_func64.zfile_func64.opaque, s->filestream, szFileName, filename_read_size) != filename_read_size)
                err = -1;
        }
        read_size -= filename_read_size;
    }

    if ((err == 0) && (extraField != NULL)) {
        if (file_info64.size_extrafield < extraFieldBufferSize)
            extra_read_size = file_info64.size_extrafield;
        else
            extra_read_size = extraFieldBufferSize;

        if (read_size != 0) {
            if (call_zseek64(&s->zfile_func64, s->filestream, read_size, 1) == 0)
                read_size = 0;
            else
                err = -1;
        }

        if ((file_info64.size_extrafield != 0) && (extraFieldBufferSize != 0)) {
            if (s->zfile_func64.zfile_func64.zread_file(s->zfile_func64.zfile_func64.opaque, s->filestream, extraField, (unsigned long)extra_read_size) != extra_read_size)
                err = -1;
        }
        read_size += file_info64.size_extrafield - extra_read_size;
    }
    else
        read_size += file_info64.size_extrafield;

    if ((err == 0) && (file_info64.size_extrafield != 0)) {
        offset_central_dir = 0;
        read_size -= file_info64.size_extrafield;
        if (read_size != 0) {
            if (call_zseek64(&s->zfile_func64, s->filestream, read_size, 1) == 0)
                read_size = 0;
            else
                err = -1;
        }

        while (offset_central_dir < file_info64.size_extrafield) {
            if (unz64local_getShort(&s->zfile_func64, s->filestream, &tag) != 0)
                err = -1;
            if (unz64local_getShort(&s->zfile_func64, s->filestream, &size) != 0)
                err = -1;

            if (tag == 1) {
                if (file_info64.uncompressed_size == 0xffffffffULL) {
                    if (unz64local_getLong64(&s->zfile_func64, s->filestream, &file_info64.uncompressed_size) != 0)
                        err = -1;
                }
                if (file_info64.compressed_size == 0xffffffffULL) {
                    if (unz64local_getLong64(&s->zfile_func64, s->filestream, &file_info64.compressed_size) != 0)
                        err = -1;
                }
                if (file_info64_internal.offset_curfile == 0xffffffffULL) {
                    if (unz64local_getLong64(&s->zfile_func64, s->filestream, &file_info64_internal.offset_curfile) != 0)
                        err = -1;
                }
                if ((int)file_info64.disk_number_start == -1) {
                    if (unz64local_getLong(&s->zfile_func64, s->filestream, &disk_number_tmp) != 0)
                        err = -1;
                }
                goto after_tag;
            }
            else {
                if (call_zseek64(&s->zfile_func64, s->filestream, size, 1) != 0)
                    err = -1;
            }
          after_tag:
            offset_central_dir += size + 4;
        }
    }

    if ((err == 0) && (szComment != NULL)) {
        if (file_info64.size_comment < commentBufferSize) {
            szComment[file_info64.size_comment] = 0;
            comment_read_size = file_info64.size_comment;
        }
        else
            comment_read_size = commentBufferSize;

        if (read_size != 0) {
            if (call_zseek64(&s->zfile_func64, s->filestream, read_size, 1) == 0)
                read_size = 0;
            else
                err = -1;
        }

        if ((file_info64.size_comment != 0) && (commentBufferSize != 0)) {
            if (s->zfile_func64.zfile_func64.zread_file(s->zfile_func64.zfile_func64.opaque, s->filestream, szComment, comment_read_size) != comment_read_size)
                err = -1;
        }
        read_size += file_info64.size_comment - comment_read_size;
    }
    else
        read_size += file_info64.size_comment;

    if ((err == 0) && (pfile_info64 != NULL))
        *pfile_info64 = file_info64;

    if ((err == 0) && (pfile_info64_internal != NULL))
        *pfile_info64_internal = file_info64_internal;

    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a8870
// SYMBOL: unzGetCurrentFileInfo64
int unzGetCurrentFileInfo64(unzFile file, unz_file_info64 *file_info64, char *szFileName, unsigned long fileNameBufferSize, void *extraField, unsigned long extraFieldBufferSize, char *szComment, unsigned long commentBufferSize)
{
    return unz64local_GetCurrentFileInfoInternal(file, file_info64, NULL, szFileName, fileNameBufferSize, extraField, extraFieldBufferSize, szComment, commentBufferSize);
}

// ADDRESS: FIRMWAREEXE 0x002a88a8
// SYMBOL: unzGetCurrentFileInfo
int unzGetCurrentFileInfo(unzFile file, unz_file_info *file_info, char *filename, unsigned long size_filename, void *extrafield, unsigned long sizeExtrafield, char *comment, unsigned long sizeComment)
{
    int err;
    unz_file_info64 file_info64;
    err = unz64local_GetCurrentFileInfoInternal(file, &file_info64, NULL, filename, size_filename, extrafield, sizeExtrafield, comment, sizeComment);
    if (err == UNZ_OK) {
        if (file_info != NULL) {
            file_info->version_made_by = file_info64.version_made_by;
            file_info->version_needed = file_info64.version_needed;
            file_info->flag_bits = file_info64.flag_bits;
            file_info->compression_method = file_info64.compression_method;
            file_info->dos_date = file_info64.dos_date;
            file_info->crc = file_info64.crc;
            file_info->size_filename = file_info64.size_filename;
            file_info->size_extrafield = file_info64.size_extrafield;
            file_info->size_comment = file_info64.size_comment;
            file_info->disk_number_start = file_info64.disk_number_start;
            file_info->internal_fa = file_info64.internal_fa;
            file_info->external_fa = file_info64.external_fa;
            file_info->modified_date = file_info64.modified_date;
            file_info->compressed_size = (uLong)file_info64.compressed_size;
            file_info->uncompressed_size = (uLong)file_info64.uncompressed_size;
        }
    }
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a896c
// SYMBOL: unzGoToFirstFile
int unzGoToFirstFile(unzFile file)
{
    int err = 0;
    unz64_s *s;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    s->pos_in_central_dir = s->offset_central_dir;
    s->num_file = 0;
    err = unz64local_GetCurrentFileInfoInternal(file, &s->cur_file_info, &s->cur_file_info_internal, NULL, NULL, 0, NULL, 0, NULL);
    s->current_file_ok = (err == UNZ_OK) ? 1 : 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a89f0
// SYMBOL: unzGoToNextFile
int unzGoToNextFile(unzFile file)
{
    int err;
    unz64_s *s;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    if (!s->current_file_ok)
        return UNZ_END_OF_LIST_OF_FILE;
    if ((s->gi.number_entry != 0xffff) && ((s->num_file + 1) == s->gi.number_entry))
        return UNZ_END_OF_LIST_OF_FILE;
    s->pos_in_central_dir += s->cur_file_info.size_filename + s->cur_file_info.size_extrafield + s->cur_file_info.size_comment + 46;
    s->num_file++;
    err = unz64local_GetCurrentFileInfoInternal(file, &s->cur_file_info, &s->cur_file_info_internal, NULL, NULL, 0, NULL, 0, NULL);
    s->current_file_ok = (err == UNZ_OK) ? 1 : 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a8c38
// SYMBOL: unzGetFilePos64
int unzGetFilePos64(unzFile file, unz64_file_pos *file_pos)
{
    unz64_s *s;

    if (file == NULL || file_pos == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    if (!s->current_file_ok)
        return UNZ_END_OF_LIST_OF_FILE;

    file_pos->pos_in_zip_directory = s->pos_in_central_dir;
    file_pos->num_of_file = s->num_file;

    return UNZ_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a8c8c
// SYMBOL: unzGetFilePos
int unzGetFilePos(unzFile file, unz64_file_pos32 *file_pos)
{
    int err;
    unz64_file_pos file_pos64;
    err = unzGetFilePos64(file, &file_pos64);
    if (err == UNZ_OK) {
        file_pos->pos_in_zip_directory = (unsigned long)file_pos64.pos_in_zip_directory;
        file_pos->num_of_file = (unsigned long)file_pos64.num_of_file;
    }
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a8cc8
// SYMBOL: unzGoToFilePos64
int unzGoToFilePos64(unzFile file, unz64_file_pos *file_pos)
{
    int err;
    unz64_s *s;
    if ((file == NULL) || (file_pos == NULL))
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    s->pos_in_central_dir = file_pos->pos_in_zip_directory;
    s->num_file = file_pos->num_of_file;
    err = unz64local_GetCurrentFileInfoInternal(file, &s->cur_file_info, &s->cur_file_info_internal, NULL, NULL, 0, NULL, 0, NULL);
    s->current_file_ok = (err == UNZ_OK) ? 1 : 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a8d4c
// SYMBOL: unzGoToFilePos
int unzGoToFilePos(unzFile file, unz64_file_pos32 *file_pos)
{
    unz64_file_pos file_pos64;
    if (file_pos == NULL)
        return UNZ_PARAMERROR;
    file_pos64.pos_in_zip_directory = file_pos->pos_in_zip_directory;
    file_pos64.num_of_file = file_pos->num_of_file;
    return unzGoToFilePos64(file, &file_pos64);
}

// ADDRESS: FIRMWAREEXE 0x002a8d90
// SYMBOL: unz64local_CheckCurrentFileCoherencyHeader
static int unz64local_CheckCurrentFileCoherencyHeader(unz64_s *s, unsigned long *size_filename_local, ZPOS64_T *compressed_size, unsigned long *size_extrafield_local)
{
    int err = 0;
    unsigned long sig;
    unsigned long tmp;
    unsigned long gpflag;
    unsigned long size_filename;
    unsigned long size_extrafield;

    *size_filename_local = 0;
    *compressed_size = 0;
    *size_extrafield_local = 0;

    if (call_zseek64(&s->zfile_func64, s->filestream, s->cur_file_info_internal.offset_curfile + s->byte_before_the_zipfile, 0) != 0)
        return -1;

    if (err == 0) {
        if (unz64local_getLong(&s->zfile_func64, s->filestream, &sig) != 0)
            err = -1;
        else if (sig != 0x04034b50)
            err = UNZ_BADZIPFILE;
    }

    if (unz64local_getShort(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &gpflag) != 0)
        err = -1;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    else {
        if ((err == 0) && (s->cur_file_info.compression_method != tmp))
            err = UNZ_BADZIPFILE;
    }
    if ((err == 0) && (s->cur_file_info.compression_method != 0) &&
        (s->cur_file_info.compression_method != 12) && (s->cur_file_info.compression_method != 8))
        err = UNZ_BADZIPFILE;

    if (unz64local_getLong(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    else {
        if ((err == 0) && (s->cur_file_info.crc != tmp) && ((gpflag & 8) == 0))
            err = UNZ_BADZIPFILE;
    }
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    else {
        if (tmp != 0xffffffff) {
            if ((err == 0) && (tmp != s->cur_file_info.compressed_size) && ((gpflag & 8) == 0))
                err = UNZ_BADZIPFILE;
        }
    }
    if (unz64local_getLong(&s->zfile_func64, s->filestream, &tmp) != 0)
        err = -1;
    else {
        if (tmp != 0xffffffff) {
            if ((err == 0) && (tmp != s->cur_file_info.uncompressed_size) && ((gpflag & 8) == 0))
                err = UNZ_BADZIPFILE;
        }
    }
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &size_filename) != 0)
        err = -1;
    else {
        if ((err == 0) && (s->cur_file_info.size_filename != size_filename))
            err = UNZ_BADZIPFILE;
    }
    *size_filename_local += size_filename;
    if (unz64local_getShort(&s->zfile_func64, s->filestream, &size_extrafield) != 0)
        err = -1;
    *compressed_size = s->cur_file_info_internal.offset_curfile + size_filename + 30;
    *size_extrafield_local = size_extrafield;
    *size_filename_local += size_extrafield;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a9448
// SYMBOL: unzGetCurrentFileZStreamPos64
ZPOS64_T unzGetCurrentFileZStreamPos64(unzFile file)
{
    unz64_s *s = (unz64_s *)file;
    if (file == NULL)
        return 0;
    file_in_zip64_read_info_s *pfile_in_zip_read_info = s->pfile_in_zip_read;
    if (pfile_in_zip_read_info == NULL)
        return 0;
    return pfile_in_zip_read_info->pos_in_zipfile + pfile_in_zip_read_info->byte_before_the_zipfile;
}

// ADDRESS: FIRMWAREEXE 0x002a9890
// SYMBOL: unztell
long unztell(unzFile file)
{
    unz64_s *s;
    file_in_zip64_read_info_s *pfile_in_zip_read_info;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    pfile_in_zip_read_info = s->pfile_in_zip_read;

    if (pfile_in_zip_read_info == NULL)
        return UNZ_PARAMERROR;

    return (long)pfile_in_zip_read_info->stream.total_out;
}

// ADDRESS: FIRMWAREEXE 0x002a98cc
// SYMBOL: unztell64
ZPOS64_T unztell64(unzFile file)
{
    unz64_s *s;
    file_in_zip64_read_info_s *pfile_in_zip_read_info;
    if (file == NULL)
        return (ZPOS64_T)-1;
    s = (unz64_s *)file;
    pfile_in_zip_read_info = s->pfile_in_zip_read;

    if (pfile_in_zip_read_info == NULL)
        return (ZPOS64_T)-1;

    return pfile_in_zip_read_info->total_out_64;
}

// ADDRESS: FIRMWAREEXE 0x002a9914
// SYMBOL: unzeof
int unzeof(unzFile file)
{
    unz64_s *s;
    file_in_zip64_read_info_s *pfile_in_zip_read_info;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    pfile_in_zip_read_info = s->pfile_in_zip_read;

    if (pfile_in_zip_read_info == NULL)
        return UNZ_PARAMERROR;

    if (pfile_in_zip_read_info->rest_read_uncompressed == 0)
        return 1;
    else
        return 0;
}

// ADDRESS: FIRMWAREEXE 0x002a995c
// SYMBOL: unzGetLocalExtrafield
unsigned long unzGetLocalExtrafield(unzFile file, void *buf, unsigned long size)
{
    unz64_s *s;
    file_in_zip64_read_info_s *pfile_in_zip_read_info;
    ZPOS64_T readSize;
    unsigned long buf_size;

    if (file == NULL)
        return (unsigned long)UNZ_PARAMERROR;
    s = (unz64_s *)file;
    pfile_in_zip_read_info = s->pfile_in_zip_read;
    if (pfile_in_zip_read_info == NULL)
        return (unsigned long)UNZ_PARAMERROR;
    readSize = (ZPOS64_T)pfile_in_zip_read_info->size_extrafield_local - pfile_in_zip_read_info->offset_extrafield_local;
    if (buf == NULL)
        return (unsigned long)readSize;
    if (readSize < (ZPOS64_T)size)
        buf_size = (unsigned long)readSize;
    else
        buf_size = size;
    if (buf_size == 0)
        return 0;
    if (call_zseek64(&pfile_in_zip_read_info->zfile_func, pfile_in_zip_read_info->filestream, pfile_in_zip_read_info->compressed_size + pfile_in_zip_read_info->offset_extrafield_local, 0) != 0)
        return (unsigned long)-1;
    if ((*(pfile_in_zip_read_info->zfile_func.zfile_func64.zread_file))(pfile_in_zip_read_info->zfile_func.zfile_func64.opaque, pfile_in_zip_read_info->filestream, buf, buf_size) != buf_size)
        return (unsigned long)-1;
    return buf_size;
}

// ADDRESS: FIRMWAREEXE 0x002a9a40
// SYMBOL: unzCloseCurrentFile
int unzCloseCurrentFile(unzFile file)
{
    int err;
    unz64_s *s;
    file_in_zip64_read_info_s *pfile_in_zip_read_info;
    err = UNZ_OK;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    pfile_in_zip_read_info = s->pfile_in_zip_read;
    if (pfile_in_zip_read_info == NULL)
        return UNZ_PARAMERROR;
    if (pfile_in_zip_read_info->rest_read_uncompressed == 0) {
        if (!pfile_in_zip_read_info->raw) {
            if (pfile_in_zip_read_info->crc32 != pfile_in_zip_read_info->crc32_expected) {
                err = UNZ_CRCERROR;
            }
        }
    }
    if (pfile_in_zip_read_info->read_buffer != NULL) {
        free(pfile_in_zip_read_info->read_buffer);
    }
    pfile_in_zip_read_info->read_buffer = NULL;
    if (pfile_in_zip_read_info->inflate_init == 8) {
        inflateEnd(&pfile_in_zip_read_info->stream);
    }
    pfile_in_zip_read_info->inflate_init = 0;
    if (pfile_in_zip_read_info != NULL) {
        free(pfile_in_zip_read_info);
    }
    s->pfile_in_zip_read = NULL;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002a9ae4
// SYMBOL: unzGetGlobalComment
unsigned long unzGetGlobalComment(unzFile file, char *comment, unsigned long commentSize)
{
    unz64_s *s;
    unsigned long commentSize2;
    if (file == NULL)
        return (unsigned long)UNZ_PARAMERROR;
    s = (unz64_s *)file;
    commentSize2 = commentSize;
    if (s->gi.size_comment < commentSize2) {
        commentSize2 = s->gi.size_comment;
    }
    if (call_zseek64(&s->zfile_func64, s->filestream, s->central_pos + 22, 0) != 0) {
        return (unsigned long)-1;
    }
    if (commentSize2 != 0) {
        *(comment) = 0;
        if ((*(s->zfile_func64.zfile_func64.zread_file))(s->zfile_func64.zfile_func64.opaque, s->filestream, comment, commentSize2) != commentSize2) {
            return (unsigned long)-1;
        }
    }
    if ((comment != NULL) && (s->gi.size_comment < commentSize)) {
        *(comment + s->gi.size_comment) = 0;
    }
    return commentSize2;
}

// ADDRESS: FIRMWAREEXE 0x002a9b90
// SYMBOL: unzGetOffset64
ZPOS64_T unzGetOffset64(unzFile file)
{
    unz64_s *s;
    if (file == NULL)
        return 0;
    s = (unz64_s *)file;
    if (!s->current_file_ok)
        return 0;
    if (s->gi.number_entry != 0) {
        if (s->gi.number_entry != 0xffff) {
            if (s->num_file == s->gi.number_entry)
                return 0;
        }
    }
    return s->pos_in_central_dir;
}

// ADDRESS: FIRMWAREEXE 0x002a9ce0
// SYMBOL: decrypt_byte
// Bound-row home is zip.c FILE twin (see TU header); unzip.c FILE twin
// 0x002a6f9c is match-lib. Last by VA (0x002a9ce0 is the highest
// anchored VA in this TU).
static int decrypt_byte(unsigned long *pkeys, const unsigned long *pcrc_32_tab)
{
    unsigned temp;
    temp = ((unsigned)(*(pkeys + 2)) & 0xffff) | 2;
    return (int)(((temp * (temp ^ 1)) >> 8) & 0xff);
}
