#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/time.h>

// TU boundary (consolidation review): third-party librtmp fragment
// (AMF @0x248be0.. + RTMP_* @0x24a768.., 19 file=-bound LIBRARY
// rows + 2 verdict-only rows carrying source= (no file=/kind/name/
// symbol/note, hence not yet counted as LIBRARY; see below),
// 21 anchored bodies total).
// Canonical home is rtmp.c/amf.c (outside this lane's writable
// scope); rows are bound to this file in
// rebrew-functions.toml, so merging needs a
// `rebrew source rehome` update in one verified change.
// Attribution: all 21 bodies are LIBRARY (librtmp 2.4,
// third_party/rtmpdump, notes "librtmp (amf.c|log.c|rtmp.c)"), never
// first-party FUNCTION; upstream homes amf.c/log.c/rtmp.c (see
// rtmp.c/amf.c). No Qt/Alibaba/Paho/zlib rows are bound here.
// Keep as-is until then; do not merge with first-party -O2/-O0 TUs
// (different provenance/cflags). Verify with
// `rebrew test src/firmwareexe/lib_batch7_rtmp.c`.
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0, dry-run):
// same-file rehome of AMFProp_GetBoolean succeeds (no-op), but
// cross-file rehome to amf.c/rtmp.c still refuses "does not
// define AMFProp_GetBoolean" / "does not define AMF_Dump".
// RTMP_Connect 0x0024f450 + send_with_timeout 0x0024cab0 are
// verdict-only rows in rebrew-functions.toml (source= plus a
// RELOC verification block, no file=/kind/name/symbol/note row,
// so `rebrew status` LIBRARY count excludes them); both verify
// RELOC in this TU and `rebrew library bind-source --dry-run`
// accepts them under their native symbols (_RTMP_Connect /
// _send_with_timeout -- the bare libc names are rejected).
// The file=/kind binding is a rebrew-functions.toml write, done
// only via the rebrew CLI (never hand-edited); bodies stay grouped
// here until then.
// match-lib audit 2026-12-14 (rebrew 6.154.0, --dry-run only; the
// --apply write goes to rebrew-functions.toml, outside this lane):
// toolchain archives Linaro 4.9.4 libstdc++.a matched 5 (EXACT 3 /
// RELOC 2, 170B: 0x33054/0x33184 _ZNSs4_Rep10_M_dispose*, 0x42fec
// _Sp_counted_base::_M_destroy, 0x5dbd0 do_widen, 0x1f3370
// do_narrow -- all already kind=LIBRARY in toml, so no new rows),
// libc_nonshared.a matched 5 new (EXACT 1 / RELOC 4, 96B:
// __libc_csu_init/fini, __stat, __fstat, stat64 @0x3975d0..),
// libgcc.a/libsupc++.a matched 0. The 5 libc_nonshared rows plus
// the 2 verdict-only rows above await a toml-writing lane running
// `rebrew match-lib --archive <libc_nonshared.a> --apply` and
// `rebrew library bind-source` (re-dry-run for the current
// input_digest after any TU edit; digests pin source+binary+toml)
// with REBREW_TOOLCHAIN_OVERLAY_DIR=$PWD/toolchains; no source
// change in this TU can create those rows (never hand-edit toml).
// LIBRARY audit re-run 2026-12-14 (rebrew 6.154.0, this lane,
// --dry-run only; third_party/* submodules are uninitialized
// here so upstream --source-dir matching cannot run, and the
// --apply/bind writes target rebrew-functions.toml, outside
// this lane): libstdc++.a 5 matched (3 EXACT / 2 RELOC, 170B,
// all already LIBRARY), libc_nonshared.a 5 matched (1 EXACT /
// 4 RELOC, 96B: __libc_csu_init 0x3975d0/64B, __libc_csu_fini
// 0x397610/2B, __stat 0x397614/10B, __fstat 0x397620/10B,
// stat64 0x39762c/10B -- no toml row yet), libgcc.a 0,
// libsupc++.a 0. Self match-lib (--source-dir this TU, default
// -O2 flags) 21 RELOC / 700B: 19 file=-bound LIBRARY + the 2
// verdict-only rows (send_with_timeout 0x0024cab0, RTMP_Connect
// 0x0024f450) -- no new rows. bind-source --dry-run accepts
// RTMP_Connect (_RTMP_Connect) and send_with_timeout
// (_send_with_timeout); bare names reject ("does not match ...
// native symbol _..."). Digests pin source+binary+toml and
// change on any TU edit (including this header), so no digest
// is recorded here -- re-dry-run for the current digest first.
// Attribution audit: 19 file=-bound rows here are LIBRARY
// (librtmp amf.c/log.c/rtmp.c notes), 0 FUNCTION; no Qt/Alibaba/
// Paho/zlib/std rows are bound in this TU, and no first-party
// FlashForge symbol is tagged LIBRARY here.
// AUTO_FIX consolidation (this lane, in-file only): bodies are
// already grouped by upstream TU in VA order (amf.c
// @0x248be0..0x24927c, log.c @0x24a768..0x24a78c, rtmp.c
// @0x24baa0..0x251360 -- 21 anchored, 0 drops, 0 dup VAs);
// canonical upstream homes amf.c/log.c/rtmp.c are outside this
// lane's writable scope and rows stay file=-bound here, so no
// cross-file split/merge was executed (rebind needs a
// toml-writing `rebrew source rehome` lane). Do not merge with
// first-party -O2/-O0 TUs.
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, this lane,
// --dry-run only): libstdc++.a (build/toolchains/gcc-linaro-
// 4.9.4-2017.01-x86_64_arm-linux-gnueabi/arm-linux-gnueabi/lib/
// libstdc++.a) 5 matched (3 EXACT / 2 RELOC, 170B, all already
// LIBRARY @0x33054/0x33184/0x42fec/0x5dbd0/0x1f3370); libc_nonshared.a
// (.../arm-linux-gnueabi/libc/usr/lib/libc_nonshared.a) 5 matched
// (1 EXACT / 4 RELOC, 96B: __libc_csu_init 0x3975d0/64B,
// __libc_csu_fini 0x397610/2B, __stat 0x397614/10B, __fstat
// 0x397620/10B, stat64 0x39762c/10B -- still no toml row);
// libgcc.a (.../lib/gcc/arm-linux-gnueabi/4.9.4/libgcc.a) 0,
// libsupc++.a 0. Self match-lib 21 RELOC / 700B (unchanged).
// third_party/rtmpdump is uninitialized in this worktree, so
// upstream --source-dir matching still cannot run; the 2 verdict-
// only rows + 5 libc_nonshared rows still await a toml-writing
// lane (`rebrew match-lib --archive ... --apply` +
// `rebrew library bind-source`, re-dry-run first). Attribution
// unchanged: 19 LIBRARY + 2 verdict-only, 0 FUNCTION, no mis-tags.
typedef struct AVal {
    char *av_val;
    int av_len;
} AVal;

typedef struct AMF3ClassDef {
    AVal cd_name;
    char cd_externalizable;
    char cd_dynamic;
    int cd_num;
    AVal *cd_props;
} AMF3ClassDef;

typedef struct AMFObject {
    int o_num;
    struct AMFObjectProperty *o_props;
} AMFObject;

/* Upstream amf.h AMFDataType (canonical spelling in amf.c TU);
 * p_type was untyped int here (same 4B slot, codegen-neutral). */
typedef enum {
    AMF_NUMBER = 0, AMF_BOOLEAN, AMF_STRING, AMF_OBJECT,
    AMF_MOVIECLIP, AMF_NULL, AMF_UNDEFINED, AMF_REFERENCE, AMF_ECMA_ARRAY,
    AMF_OBJECT_END, AMF_STRICT_ARRAY, AMF_DATE, AMF_LONG_STRING,
    AMF_UNSUPPORTED, AMF_RECORDSET, AMF_XML_DOC, AMF_TYPED_OBJECT,
    AMF_AVMPLUS, AMF_INVALID = 0xff
} AMFDataType;

typedef struct AMFObjectProperty {
    AVal p_name;
    AMFDataType p_type;
    union {
        double p_number;
        AVal p_aval;
        AMFObject p_object;
    } p_vu;
    int16_t p_UTCoffset;
} AMFObjectProperty;

typedef struct RTMPPacket {
    uint8_t m_headerType;
    uint8_t m_packetType;
    uint8_t m_hasAbsTimestamp;
    int m_nChannel;
    uint32_t m_nTimeStamp;
    int32_t m_nInfoField2;
    uint32_t m_nBodySize;
    uint32_t m_nBytesRead;
    struct RTMPChunk *m_chunk; /* upstream RTMPChunk* (was void*, same 4B slot) */
    char *m_body;
} RTMPPacket;

typedef struct RTMPSockBuf {
    int sb_socket;
    int sb_size;
    char *sb_start;
    char sb_buf[16384];
    int sb_timedout;
    void *sb_ssl;
} RTMPSockBuf;

// RTMP layout note (see rtmp.c): +0x14 is shared with rtmp.c's
// m_nBufferMS, +0x2c with m_nServerBW, +0x30 with m_nClientBW; the two
// TUs use different names for the same upstream slots. Both spellings
// are RELOC-verified in place, and this TU's 0x41f8 sizeof tail drives
// RTMP_Alloc's calloc size. RTMP_UpdateBufferMS (0x24dd5c) loads
// [r0,#0x14] as the SendCtrl arg and [r0,#0x18] as the stream id, so
// +0x14 here is the buffer-ms value (rtmp.c m_nBufferMS; RTMP_Init
// stores 30000 there @0x24bc1a str.w [r4,#20]; upstream rtmp.c:343).
// Field names/types/offsets below are upstream librtmp
// third_party/rtmpdump/librtmp/rtmp.h RTMP/RTMP_LNK in order
// (m_inChunkSize @+0x00 .. Link @+0x40f4; CRYPTO tail included,
// sizeof 0x41f8). Former pad6/RTMPLinkTail ranges are those
// upstream fields, now named (only m_bPlaying/m_stream_id/
// m_pauseStamp/m_mediaChannel/m_nServerBW/m_nBufferMS/m_numCalls/
// m_methodCalls/m_channelsAllocatedIn/m_channelTimestamp and
// Link.hostname/sockshost/socksport/port are accessed in this TU).
// Correction: the uint8_t at +0x34 is upstream m_nClientBW2, not
// "m_bSendCtrl" (RTMP_Init stores 2 there
// @0x24bc1e strb.w [r4,#52]; upstream rtmp.c `r->m_nClientBW2 = 2;`).
// rtmp.c (out of scope) still spells +0x34 m_bSendCtrl; do not sync
// this TU back without upstream evidence.
// Binary cross-check: Link @+0x40f4 (RTMP_Connect @0x24f450 loads
// hostname.av_len [r0,#0x40f8], &sockshost +0x40fc, socksport
// uhalf @+0x4194, port @+0x4196); upstream offsets match exactly
// (socksport = Link+0xa0). Earlier 0x10-skew claim was wrong: it
// omitted m_read (48B) from the accumulation.
typedef struct RTMPChunk {
    int c_headerSize;               // +0x00
    int c_chunkSize;                // +0x04
    char *c_chunk;                  // +0x08
    char c_header[18];              // +0x0c (RTMP_MAX_HEADER_SIZE)
} RTMPChunk;

/* Upstream rtmp.h RTMP_METHOD (12B {AVal name; int num;}); m_methodCalls
 * and AV_erase's first arg were void* here (same 4B pointer slot). */
typedef struct RTMP_METHOD {
    AVal name;
    int num;
} RTMP_METHOD;

typedef struct RTMP_READ {
    char *buf;                  // +0x00
    char *bufpos;               // +0x04
    unsigned int buflen;        // +0x08
    uint32_t timestamp;         // +0x0c
    uint8_t dataType;           // +0x10
    uint8_t flags;              // +0x11
    int8_t status;              // +0x12
    uint8_t initialFrameType;   // +0x13
    uint32_t nResumeTS;         // +0x14
    char *metaHeader;           // +0x18
    char *initialFrame;         // +0x1c
    uint32_t nMetaHeaderSize;   // +0x20
    uint32_t nInitialFrameSize; // +0x24
    uint32_t nIgnoredFrameCounter;     // +0x28
    uint32_t nIgnoredFlvFrameCounter;  // +0x2c
} RTMP_READ;

typedef struct RTMP_LNK {
    AVal hostname;       // +0x00
    AVal sockshost;      // +0x08
    AVal playpath0;      // +0x10
    AVal playpath;       // +0x18
    AVal tcUrl;          // +0x20
    AVal swfUrl;         // +0x28
    AVal pageUrl;        // +0x30
    AVal app;            // +0x38
    AVal auth;           // +0x40
    AVal flashVer;       // +0x48
    AVal subscribepath;  // +0x50
    AVal usherToken;     // +0x58
    AVal token;          // +0x60
    AVal pubUser;        // +0x68
    AVal pubPasswd;      // +0x70
    AMFObject extras;    // +0x78
    int edepth;          // +0x80
    int seekTime;        // +0x84
    int stopTime;        // +0x88
    int lFlags;          // +0x8c
    int swfAge;          // +0x90
    int protocol;        // +0x94
    int timeout;         // +0x98
    int pFlags;          // +0x9c
    unsigned short socksport; // +0xa0
    unsigned short port;      // +0xa2
    /* CRYPTO tail (stock build defines CRYPTO; rtmp.c maps
     * Link.SWFHash/swfAge): dh/rc4 keys, SWFSize, hash, verify. */
    void *dh;            // +0xa4
    void *rc4keyIn;      // +0xa8
    void *rc4keyOut;     // +0xac
    uint32_t SWFSize;    // +0xb0
    uint8_t SWFHash[32]; // +0xb4 (RTMP_SWF_HASHLEN)
    char SWFVerificationResponse[42]; // +0xd4 upstream char[32+10] (RTMP_SWF_HASHLEN+10)
} RTMP_LNK;

typedef struct RTMP {
    int m_inChunkSize;          // +0x00 (RTMP_Init stores 128 @0x24bc16)
    int m_outChunkSize;         // +0x04 (RTMP_Init stores 128 @0x24bc18)
    int m_nBWCheckCounter;      // +0x08
    int m_nBytesIn;             // +0x0c
    int m_nBytesInSent;         // +0x10
    int m_nBufferMS;            // +0x14 (rtmp.c: m_nBufferMS)
    int m_stream_id;            // +0x18
    int m_mediaChannel;         // +0x1c
    uint32_t m_mediaStamp;      // +0x20
    uint32_t m_pauseStamp;      // +0x24
    int m_pausing;              // +0x28
    int m_nServerBW;            // +0x2c
    int m_nClientBW;            // +0x30 (rtmp.c: RTMP_Init stores 2500000)
    uint8_t m_nClientBW2;       // +0x34 (upstream: RTMP_Init stores 2 @0x24bc1e)
    uint8_t m_bPlaying;         // +0x35
    uint8_t m_bSendEncoding;    // +0x36
    uint8_t m_bSendCounter;     // +0x37
    int m_numInvokes;           // +0x38
    int m_numCalls;             // +0x3c
    RTMP_METHOD *m_methodCalls; // +0x40 (upstream RTMP_METHOD*)
    int m_channelsAllocatedIn;  // +0x44
    int m_channelsAllocatedOut; // +0x48
    RTMPPacket **m_vecChannelsIn;  // +0x4c
    RTMPPacket **m_vecChannelsOut; // +0x50
    int *m_channelTimestamp;    // +0x54
    double m_fAudioCodecs;  // +0x58 (8-byte aligned in stock EABI)
    double m_fVideoCodecs;  // +0x60
    double m_fEncoding;     // +0x68
    double m_fDuration;     // +0x70 (rtmp.c GetDuration @0x24bc50)
    int m_msgCounter;       // +0x78
    int m_polling;          // +0x7c
    int m_resplen;          // +0x80
    int m_unackd;           // +0x84
    AVal m_clientID;        // +0x88
    RTMP_READ m_read;       // +0x90 (48B)
    RTMPPacket m_write;     // +0xc0 (32B)
    RTMPSockBuf m_sb;       // +0xe0 (rtmp.c m_sb_socket @+0xe0)
    RTMP_LNK Link;          // +0x40f4 (260B; RTMP_Connect @0x24f450)
} RTMP;

// Offset pins (canonical per rtmp.c RTMP_Init stores + this TU's
// RTMP_UpdateBufferMS/DeleteStream/Pause/SendServerBW loads):
// guard against accidental pad edits; emit no code.
_Static_assert(sizeof(RTMP) == 0x41f8, "RTMP size");
_Static_assert(offsetof(RTMP, m_nBufferMS) == 0x14, "RTMP_m_nBufferMS");
_Static_assert(offsetof(RTMP, m_stream_id) == 0x18, "RTMP_m_stream_id");
_Static_assert(offsetof(RTMP, m_nServerBW) == 0x2c, "RTMP_m_nServerBW");
_Static_assert(offsetof(RTMP, m_nClientBW) == 0x30, "RTMP_m_nClientBW");
_Static_assert(offsetof(RTMP, m_nClientBW2) == 0x34, "RTMP_m_nClientBW2");
_Static_assert(offsetof(RTMP, m_bSendCounter) == 0x37, "RTMP_m_bSendCounter");
_Static_assert(offsetof(RTMP, m_numInvokes) == 0x38, "RTMP_m_numInvokes");
_Static_assert(offsetof(RTMP, m_vecChannelsOut) == 0x50, "RTMP_m_vecChannelsOut");
_Static_assert(offsetof(RTMP, m_channelTimestamp) == 0x54, "RTMP_m_channelTimestamp");
_Static_assert(offsetof(RTMP, m_fDuration) == 0x70, "RTMP_m_fDuration");
_Static_assert(offsetof(RTMP, m_read) == 0x90, "RTMP_m_read");
_Static_assert(offsetof(RTMP, m_write) == 0xc0, "RTMP_m_write");
_Static_assert(offsetof(RTMP, m_sb) == 0xe0, "RTMP_m_sb");
_Static_assert(offsetof(RTMP, Link) == 0x40f4, "RTMP_Link");
_Static_assert(offsetof(RTMP, Link.hostname) == 0x40f4, "Link_hostname");
_Static_assert(offsetof(RTMP, Link.sockshost) == 0x40fc, "Link_sockshost");
_Static_assert(offsetof(RTMP, Link.protocol) == 0x4188, "Link_protocol");
_Static_assert(offsetof(RTMP, Link.socksport) == 0x4194, "Link_socksport");
_Static_assert(offsetof(RTMP, Link.port) == 0x4196, "Link_port");
_Static_assert(sizeof(RTMP_READ) == 48, "RTMP_READ size");
_Static_assert(sizeof(RTMPPacket) == 32, "RTMPPacket size");

typedef void (RTMP_LogCallback)(int level, const char *fmt, va_list);

/* log.h RTMP_LogLevel (upstream enum; RTMP_debuglevel has enum type,
 * stored as a 4B .data word): named here so the LogSetLevel/GetLevel
 * signatures below match log.h exactly. */
typedef enum {
    RTMP_LOGCRIT = 0, RTMP_LOGERROR, RTMP_LOGWARNING, RTMP_LOGINFO,
    RTMP_LOGDEBUG, RTMP_LOGDEBUG2, RTMP_LOGALL
} RTMP_LogLevel;
#define RTMP_MAX_HEADER_SIZE 18 /* rtmp.h; RTMPPacket_Free's m_body bias */

/* Log state adjacency (firmwareExe .symtab/.data): RTMP_LogSetOutput
 * stores FILE* at 0x6a2520 (fmsg, .bss sec26, 4B); rtmp_log_default
 * (0x24a6c0) reads [0x6a2520+4]=neednl then, when set, clears it and
 * puts "\n". RTMP_LogSetCallback stores the callback pointer at
 * [0x6a07b8+4] (cb, .data sec25, 4B, init 0x0024a6c1 =
 * rtmp_log_default|1): the .data word at 0x6a07b8 is RTMP_debuglevel
 * (=1, sec25 4B), immediately followed by cb. This TU keeps cb as a
 * separate static (2 relocs, RELOC): the access offset is the same,
 * but the initializer must match stock .data (was zero-init .bss here:
 * a zero cb would fault in RTMP_Log's blx r3 @0x24a7c0 before any
 * RTMP_LogSetCallback call). Upstream log.c declares the pair on one
 * line: `static RTMP_LogCallback rtmp_log_default, *cb =
 * rtmp_log_default;` (pointer-copy init, not a deref-copy); this TU
 * keeps the same init via the extern declaration below.
 * rtmp_log_default (LOCAL @0x24a6c0 168B) is defined by the unbound
 * log.c row, same extern pattern as RTMP_Log below.
 * clk_tck (0x6a2528, .bss) sits between neednl and the next TU block;
 * RTMP_ctrlC is 0x724dcc (.bss sec26, 4B). */
static FILE *fmsg;
/* neednl/clk_tck above are documented binary slots only; no function
 * in this TU accesses them, so they are not declared here. */
RTMP_LogLevel RTMP_debuglevel = RTMP_LOGERROR; /* =1, log.c initializer */
/* Upstream log.c: `static void rtmp_log_default(...)` (LOCAL
 * @0x24a6c0 168B .text sec13 in firmwareExe .symtab). Declared
 * static (not extern) here to match that bind; defined in log.c's
 * TU (unbound row), same pattern as RTMP_Log below. Reloc-identical
 * to the extern spelling (verified: same .o relocs/symbols). */
static void rtmp_log_default(int level, const char *fmt, va_list args);
static RTMP_LogCallback *cb = rtmp_log_default;
int RTMP_ctrlC;

extern void SSL_CTX_free(void *ctx);
extern int SSL_write(void *ssl, const char *buf, int len);
extern int RTMP_SendCtrl(RTMP *r, short nType, unsigned int nObject, unsigned int nTime);
/* Upstream rtmp.c: `static void AV_erase(RTMP_METHOD*, ...)`
 * (LOCAL @0x24b03c 104B .text sec13; rtmp.h RTMP_METHOD 12B). */
static void AV_erase(RTMP_METHOD *vals, int *num, int i, int freeit);
extern int RTMP_SendCreateStream(RTMP *r);
extern int RTMP_ConnectStream(RTMP *r, int seekTime);
extern int RTMP_SendPause(RTMP *r, int DoPause, int dTime);
/* Upstream rtmp.c:119 `static int SendDeleteStream(RTMP*, double)`
 * (LOCAL @0x24d800 128B .text sec13); was extern here, RTMP_Delete-
 * Stream passes m_stream_id (int) converted to double -- matches
 * upstream `SendDeleteStream(r, r->m_stream_id)` @rtmp.c:1175. */
static int SendDeleteStream(RTMP *r, double dStreamId);
extern char *AMF_EncodeInt32(char *output, char *outend, int nVal);
extern int RTMP_SendPacket(RTMP *r, RTMPPacket *packet, int queue);
extern void AMFProp_Dump(AMFObjectProperty *prop);
#ifdef __GNUC__
extern void RTMP_Log(int level, const char *format, ...)
    __attribute__((__format__(__printf__, 2, 3)));
#else
extern void RTMP_Log(int level, const char *format, ...);
#endif

// ============================================================
// amf.c cluster (upstream librtmp amf.c, VA 0x00248be0..;
// bodies VA-ascending, LIBRARY -- see TU header above).
// ============================================================
// ADDRESS: FIRMWAREEXE 0x00248be0
int AMFProp_GetBoolean(AMFObjectProperty *prop)
{
    return prop->p_vu.p_number != 0;
}

// ADDRESS: FIRMWAREEXE 0x00249040
void AMF_Dump(AMFObject *obj)
{
    int n;
    RTMP_Log(4, "(object begin)");
    for (n = 0; n < obj->o_num; n++) {
        AMFProp_Dump(&obj->o_props[n]);
    }
    RTMP_Log(4, "(object end)");
}

// ADDRESS: FIRMWAREEXE 0x0024927c
void AMF3CD_AddProp(AMF3ClassDef *cd, AVal *prop)
{
    if (!(cd->cd_num & 0x0f))
        cd->cd_props = (AVal *)realloc(cd->cd_props, (cd->cd_num + 16) * sizeof(AVal));
    cd->cd_props[cd->cd_num++] = *prop;
}

// ============================================================
// log.c cluster (upstream librtmp log.c, VA 0x0024a768..;
// LIBRARY). Log state (fmsg/cb/RTMP_debuglevel) declared above.
// ============================================================
// ADDRESS: FIRMWAREEXE 0x0024a768
void RTMP_LogSetOutput(FILE *file)
{
    fmsg = file;
}

// ADDRESS: FIRMWAREEXE 0x0024a774
void RTMP_LogSetLevel(RTMP_LogLevel level)
{
    RTMP_debuglevel = level;
}

// ADDRESS: FIRMWAREEXE 0x0024a780
void RTMP_LogSetCallback(RTMP_LogCallback *cbp)
{
    cb = cbp;
}

// ADDRESS: FIRMWAREEXE 0x0024a78c
RTMP_LogLevel RTMP_LogGetLevel(void)
{
    return RTMP_debuglevel;
}

// ============================================================
// rtmp.c cluster (upstream librtmp rtmp.c, VA 0x0024baa0..;
// LIBRARY, incl. verdict-only RTMP_Connect/send_with_timeout).
// ============================================================
// ADDRESS: FIRMWAREEXE 0x0024baa0
void RTMP_UserInterrupt(void)
{
    RTMP_ctrlC = 1;
}

// ADDRESS: FIRMWAREEXE 0x0024bad0
void RTMPPacket_Free(RTMPPacket *p)
{
    if (p->m_body) {
        free(p->m_body - RTMP_MAX_HEADER_SIZE);
        p->m_body = NULL;
    }
}

// ADDRESS: FIRMWAREEXE 0x0024bbac
void RTMP_TLS_FreeServerContext(void *ctx)
{
    SSL_CTX_free(ctx);
}

// ADDRESS: FIRMWAREEXE 0x0024bbb0
RTMP *RTMP_Alloc(void)
{
    return (RTMP *)calloc(1, sizeof(RTMP));
}

// ADDRESS: FIRMWAREEXE 0x0024bbbc
void RTMP_Free(RTMP *r)
{
    free(r);
}

// ADDRESS: FIRMWAREEXE 0x0024c698
void RTMP_DropRequest(RTMP *r, int i, int freeit)
{
    AV_erase(r->m_methodCalls, &r->m_numCalls, i, freeit);
}

// ADDRESS: FIRMWAREEXE 0x0024cab0
// SYMBOL: send_with_timeout
int send_with_timeout(int sock, const char *buf, int len, int timeout)
{
    fd_set wfds;
    struct timeval tv;
    FD_ZERO(&wfds);
    FD_SET(sock, &wfds);
    tv.tv_sec = timeout;
    tv.tv_usec = 0;
    if (select(sock + 1, NULL, &wfds, NULL, &tv) <= 0)
        return -1;
    return send(sock, buf, len, 0);
}

// ADDRESS: FIRMWAREEXE 0x0024cb30
int RTMPSockBuf_Send(RTMPSockBuf *sb, const char *buf, int len)
{
    if (sb->sb_ssl)
        return SSL_write(sb->sb_ssl, buf, len);
    return send_with_timeout(sb->sb_socket, buf, len, 5);
}

// ADDRESS: FIRMWAREEXE 0x0024d880
void RTMP_DeleteStream(RTMP *r)
{
    if (r->m_stream_id < 0)
        return;
    r->m_bPlaying = 0;
    SendDeleteStream(r, r->m_stream_id);
    r->m_stream_id = -1;
}

// ADDRESS: FIRMWAREEXE 0x0024db10
int RTMP_Pause(RTMP *r, int DoPause)
{
    if (DoPause)
        r->m_pauseStamp = r->m_mediaChannel < r->m_channelsAllocatedIn ?
            r->m_channelTimestamp[r->m_mediaChannel] : 0;
    return RTMP_SendPause(r, DoPause, r->m_pauseStamp);
}

// ADDRESS: FIRMWAREEXE 0x0024dbc8
int RTMP_SendServerBW(RTMP *r)
{
    RTMPPacket packet;
    char pbuf[256], *pend = pbuf + sizeof(pbuf);

    packet.m_nChannel = 0x02;
    packet.m_headerType = 0;
    packet.m_packetType = 0x05;
    packet.m_nTimeStamp = 0;
    packet.m_nInfoField2 = 0;
    packet.m_hasAbsTimestamp = 0;
    packet.m_body = pbuf + 18;
    packet.m_nBodySize = 4;

    AMF_EncodeInt32(packet.m_body, pend, r->m_nServerBW);
    return RTMP_SendPacket(r, &packet, 0);
}

// ADDRESS: FIRMWAREEXE 0x0024dd5c
void RTMP_UpdateBufferMS(RTMP *r)
{
    RTMP_SendCtrl(r, 3, r->m_stream_id, r->m_nBufferMS);
}

// Link tail accessed by RTMP_Connect below is RTMP::Link (upstream
// RTMP_LNK, @+0x40f4): RTMP_Connect @0x24f450 loads av_len
// [r0,#0x40f8], passes &hostname +0x40f4 and &sockshost +0x40fc to
// add_addr_info @0x24b0a4, loads socksport (uhalf) @+0x4194 and
// port @+0x4196, stores m_bSendCounter @+0x37. Upstream offsets
// match the binary exactly; the former RTMPLinkTail pad view is
// gone (offsets now pinned by the RTMP _Static_asserts above).

/* Upstream rtmp.c:871 `static int add_addr_info(...)`
 * (LOCAL @0x24b0a4 144B .text sec13). */
static int add_addr_info(struct sockaddr_in *service, AVal *host, int port);
extern int RTMP_Connect0(RTMP *r, struct sockaddr *addr);
extern int RTMP_Connect1(RTMP *r, RTMPPacket *cp);

// ADDRESS: FIRMWAREEXE 0x0024f450
// SYMBOL: RTMP_Connect
int RTMP_Connect(RTMP *r, RTMPPacket *cp)
{
    struct sockaddr_in service;
    if (!r->Link.hostname.av_len)
        return 0;
    memset(&service, 0, sizeof(service));
    service.sin_family = 2;
    if (r->Link.socksport) {
        if (!add_addr_info(&service, &r->Link.sockshost, r->Link.socksport))
            return 0;
    } else {
        if (!add_addr_info(&service, &r->Link.hostname, r->Link.port))
            return 0;
    }
    if (!RTMP_Connect0(r, (struct sockaddr *)&service))
        return 0;
    r->m_bSendCounter = 1;
    return RTMP_Connect1(r, cp);
}

// ADDRESS: FIRMWAREEXE 0x00251360
int RTMP_ReconnectStream(RTMP *r, int seekTime)
{
    RTMP_DeleteStream(r);
    RTMP_SendCreateStream(r);
    return RTMP_ConnectStream(r, seekTime);
}
