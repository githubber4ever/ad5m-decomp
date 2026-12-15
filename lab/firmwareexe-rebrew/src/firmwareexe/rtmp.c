#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
extern void __assert_fail(const char *, const char *, unsigned int,
                          const char *);

// TU layout: librtmp rtmp.c subset -O2 (handshake.h helpers
// GetDigestOffset/GetDHOffset* + RTMP_* accessors). 13 anchored
// bodies: 9 carry file= toml rows (EXACT, this file);
// GetDHOffset2/GetDHOffset1/GetDigestOffset1/RTMP_Init carry
// ADDRESS/SYMBOL anchors + bodies here with verification-only
// toml rows (RELOC, no file= binding -- do not hand-edit toml).
// Per-file `rebrew test src/firmwareexe/rtmp.c --no-promote`
// passes all 13 (9 EXACT + 4 RELOC); `test --all` currently
// surfaces only the 9 file=-bound rows. ADDRESS order is
// deliberately non-monotonic:
// GetDigestOffset2 0x24b134 leads, the RTMPPacket/RTMP
// accessors follow 0x24bab0.., then the __assert_fail
// anchor prime recreates stock .rodata pooling for the handshake
// helpers at 0x24b588..0x24b63c, with RTMP_Init 0x24bbc0 last.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): 9 LIBRARY toml rows bound here (librtmp, already recorded; upstream librtmp dry-run 56/-O2 all already LIBRARY, 0 new);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.
// Do not VA-sort across the anchor prime -- the __func__ pool order
// (and thus EXACT/RELOC) regresses.
// AUTO_FIX consolidation (this lane, in-file only): planner
// (STT_FILE rtmp.c, -O2) = 72 matched, movable=15
// (0x0024baa0..0x00251dec) currently in lib_batch7_rtmp.c; this
// TU already is the canonical rtmp.c home for its 13 anchors
// (9 EXACT file=-bound + 4 RELOC). No bodies moved here: the
// 15 movable bodies live in lib_batch7_rtmp.c and their toml
// rows need a rehome to this file -- both the sibling TU and
// rebrew-functions.toml are outside this lane's writable scope
// (dry-run rehome of e.g. RTMP_Connect 0x0024f450 refuses: no
// function row; it is verdict-only in lib_batch7_rtmp.c).
// Absorbing them without rehome would duplicate ADDRESS anchors.

// RTMPPacket layout is byte-identical in lib_batch7_rtmp.c (the other TU
// defining this type); both use the same field order. 32-bit offsets:
//   +0x00 m_headerType       +0x08 m_nTimeStamp
//   +0x01 m_packetType       +0x0c m_nInfoField2
//   +0x02 m_hasAbsTimestamp  +0x10 m_nBodySize
//   +0x03 (implicit pad)     +0x14 m_nBytesRead
//   +0x04 m_nChannel         +0x18 m_chunk
//                            +0x1c m_body              sizeof = 0x20
typedef struct RTMPChunk {
    int c_headerSize;               // +0x00
    int c_chunkSize;                // +0x04
    char *c_chunk;                  // +0x08
    char c_header[18];              // +0x0c (RTMP_MAX_HEADER_SIZE)
} RTMPChunk;

typedef struct RTMPPacket {
    uint8_t m_headerType;       // +0x00
    uint8_t m_packetType;       // +0x01
    uint8_t m_hasAbsTimestamp;  // +0x02
    int m_nChannel;             // +0x04 (0x03 is alignment pad)
    uint32_t m_nTimeStamp;      // +0x08
    int32_t m_nInfoField2;      // +0x0c
    uint32_t m_nBodySize;       // +0x10
    uint32_t m_nBytesRead;      // +0x14
    struct RTMPChunk *m_chunk; // +0x18 (upstream RTMPChunk*; was void*)
    char *m_body;               // +0x1c
} RTMPPacket;

// Canonical librtmp sub-objects (upstream rtmp.h, identical spelling
// in lib_batch7_rtmp.c): consolidates this TU's former flat
// m_sb_*/m_link_*/m_read_*/m_write_* word lists into the named
// sub-structs they were carved from. Byte spans/offsets unchanged
// (pinned by _Static_asserts below RTMP); accessed slots keep their
// stock offsets, so EXACT/RELOC codegen is unchanged.
typedef struct AVal {
    char *av_val;
    int av_len;
} AVal;

typedef struct AMFObject {
    int o_num;
    struct AMFObjectProperty *o_props;
} AMFObject;

typedef struct RTMP_METHOD {
    AVal name;
    int num;
} RTMP_METHOD;

typedef struct RTMP_READ {
    char *buf;                  // +0x90 (m_read.buf)
    char *bufpos;               // +0x94
    unsigned int buflen;        // +0x98
    uint32_t timestamp;         // +0x9c
    uint8_t dataType;           // +0xa0
    uint8_t flags;              // +0xa1
    int8_t status;              // +0xa2
    uint8_t initialFrameType;   // +0xa3
    uint32_t nResumeTS;         // +0xa4
    char *metaHeader;           // +0xa8
    char *initialFrame;         // +0xac
    uint32_t nMetaHeaderSize;   // +0xb0
    uint32_t nInitialFrameSize; // +0xb4
    uint32_t nIgnoredFrameCounter;     // +0xb8
    uint32_t nIgnoredFlvFrameCounter;  // +0xbc
} RTMP_READ;

typedef struct RTMPSockBuf {
    int sb_socket;            // +0xe0 (m_sb.sb_socket)
    int sb_size;              // +0xe4
    char *sb_start;           // +0xe8
    char sb_buf[16384];       // +0xec
    int sb_timedout;          // +0x40ec
    void *sb_ssl;             // +0x40f0
} RTMPSockBuf;

typedef struct RTMP_LNK {
    AVal hostname;       // +0x40f4
    AVal sockshost;      // +0x40fc
    AVal playpath0;      // +0x4104
    AVal playpath;       // +0x410c
    AVal tcUrl;          // +0x4114
    AVal swfUrl;         // +0x411c
    AVal pageUrl;        // +0x4124
    AVal app;            // +0x412c
    AVal auth;           // +0x4134
    AVal flashVer;       // +0x413c
    AVal subscribepath;  // +0x4144
    AVal usherToken;     // +0x414c
    AVal token;          // +0x4154
    AVal pubUser;        // +0x415c
    AVal pubPasswd;      // +0x4164
    AMFObject extras;    // +0x416c
    int edepth;          // +0x4174
    int seekTime;        // +0x4178
    int stopTime;        // +0x417c
    int lFlags;          // +0x4180
    int swfAge;          // +0x4184 (RTMP_Init stores 30)
    int protocol;        // +0x4188 (Link.protocol)
    int timeout;         // +0x418c (RTMP_Init stores 30)
    int pFlags;          // +0x4190
    unsigned short socksport; // +0x4194
    unsigned short port;      // +0x4196
    void *dh;            // +0x4198
    void *rc4keyIn;      // +0x419c
    void *rc4keyOut;     // +0x41a0
    uint32_t SWFSize;    // +0x41a4
    uint8_t SWFHash[32]; // +0x41a8
    char SWFVerificationResponse[42]; // +0x41c8
} RTMP_LNK;

// RTMP layout used by this TU. Verified pads sum to the commented offsets:
//   +0x14 m_nBufferMS        +0xe0 m_sb.sb_socket
//   +0x70 m_fDuration         +0x40ec m_sb.sb_timedout
//   +0x4188 Link.protocol
// lib_batch7_rtmp.c (the other TU defining RTMP/RTMPSockBuf) accesses the
// same +0x14 slot as m_nBufferMS (RTMP_UpdateBufferMS) and the +0x34 slot
// as m_nClientBW2 (upstream librtmp rtmp.h; RTMP_Init stores 2 there
// @0x24bc1e strb.w [r4,#52]). Both offsets are byte-verified (EXACT/RELOC
// in rebrew-functions.toml). sizeof(RTMP) == 0x41f8, matching
// lib_batch7_rtmp.c's tail and RTMP_Init's memset extent (stores at
// +0x4184/+0x4188/+0x418c plus trailing pad to 0x41f8).
typedef struct RTMP {
    // Upstream librtmp rtmp.h head (lib_batch7_rtmp.c RTMP):
    // m_inChunkSize/m_outChunkSize @+0x00/+0x04; RTMP_Init stores
    // 128 @0x24bc16/0x24bc18. The former m_link_timeout/
    // m_connect_timeout names here were not upstream fields (the
    // Link timeout is the +0x418c slot below).
    int m_inChunkSize;          // +0x00 (RTMP_Init stores 128)
    int m_outChunkSize;         // +0x04 (RTMP_Init stores 128)
    // Head @+0x08..+0x14 carved per canonical lib_batch7_rtmp.c RTMP
    // (upstream rtmp.h; offset pins there verified RELOC). Types are
    // plain int/uint32 words: no accessor in this TU touches them, so
    // spelling is offset-identical and RTMP_Init codegen unchanged.
    int m_nBWCheckCounter;      // +0x08
    int m_nBytesIn;             // +0x0c
    int m_nBytesInSent;         // +0x10
    int m_nBufferMS;            // +0x14
    int m_stream_id;            // +0x18
    int m_mediaChannel;         // +0x1c
    uint32_t m_mediaStamp;      // +0x20
    uint32_t m_pauseStamp;      // +0x24
    int m_pausing;              // +0x28
    int m_nServerBW;            // +0x2c (RTMP_Init stores 2500000)
    int m_nClientBW;            // +0x30 (RTMP_Init stores 2500000)
    uint8_t m_nClientBW2;       // +0x34 (RTMP_Init stores 2 @0x24bc1e)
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
    // Upstream librtmp rtmp.h double quartet @+0x58..+0x78, per the
    // canonical lib_batch7_rtmp.c RTMP spelling (m_fAudioCodecs/
    // m_fVideoCodecs/m_fEncoding/m_fDuration). Stock RTMP_Init
    // stores 3191.0 @+0x58 and 252.0 @+0x60 (m_fAudioCodecs/
    // m_fVideoCodecs slots); the former m_dDuration2/m_dTimeout
    // names were local inventions with no accessor evidence.
    double m_fAudioCodecs;      // +0x58 (RTMP_Init stores 3191.0)
    double m_fVideoCodecs;      // +0x60 (RTMP_Init stores 252.0)
    double m_fEncoding;         // +0x68 (pad1c slot; untouched by RTMP_Init)
    double m_fDuration;         // +0x70
    int m_msgCounter;           // +0x78
    int m_polling;              // +0x7c
    int m_resplen;              // +0x80
    int m_unackd;               // +0x84
    AVal m_clientID;            // +0x88
    RTMP_READ m_read;           // +0x90 (48B)
    RTMPPacket m_write;         // +0xc0 (32B)
    RTMPSockBuf m_sb;           // +0xe0
    RTMP_LNK Link;              // +0x40f4 (RTMP_LNK; tail pad to sizeof
                                // 0x41f8 is RTMP_LNK's own alignment pad)
} RTMP;

_Static_assert(sizeof(RTMP) == 0x41f8,
               "RTMP size must match RTMP_Init memset extent");
_Static_assert(sizeof(RTMP_READ) == 48, "RTMP_READ size");
_Static_assert(sizeof(RTMPPacket) == 0x20, "RTMPPacket size");
_Static_assert(offsetof(RTMP, m_read) == 0x90, "RTMP_m_read");
_Static_assert(offsetof(RTMP, m_write) == 0xc0, "RTMP_m_write");
_Static_assert(offsetof(RTMP, m_sb) == 0xe0, "RTMP_m_sb");
_Static_assert(offsetof(RTMP, m_sb.sb_timedout) == 0x40ec, "RTMP_m_sb_timedout");
_Static_assert(offsetof(RTMP, Link) == 0x40f4, "RTMP_Link");
_Static_assert(offsetof(RTMP, Link.protocol) == 0x4188, "RTMP_Link_protocol");
_Static_assert(offsetof(RTMP, Link.timeout) == 0x418c, "RTMP_Link_timeout");
_Static_assert(offsetof(RTMP, Link.swfAge) == 0x4184, "RTMP_Link_swfAge");

// ADDRESS: FIRMWAREEXE 0x0024b134
// SYMBOL: GetDigestOffset2
unsigned int GetDigestOffset2(uint8_t *handshake, unsigned int len)
{
    // Handshake digest bytes at handshake[772..775]; result in [776, 1503].
    // Index arithmetic (not repeated ptr++) keeps the four loads identical
    // in codegen while making the offsets auditable.
    unsigned int offset = 0;
    (void)len;
    offset += handshake[772];
    offset += handshake[773];
    offset += handshake[774];
    offset += handshake[775];
    return (offset % 728) + 776;
}

// ADDRESS: FIRMWAREEXE 0x0024bab0
// SYMBOL: RTMPPacket_Reset
void RTMPPacket_Reset(RTMPPacket *p)
{
    // Order follows the binary's store sequence (headerType, packetType,
    // nChannel, nTimeStamp, nInfoField2, hasAbsTimestamp, nBodySize,
    // nBytesRead), not declaration order.
    p->m_headerType = 0;
    p->m_packetType = 0;
    p->m_nChannel = 0;
    p->m_nTimeStamp = 0;
    p->m_nInfoField2 = 0;
    p->m_hasAbsTimestamp = 0;
    p->m_nBodySize = 0;
    p->m_nBytesRead = 0;
}

// Upstream librtmp/rtmp.h defines (RTMP_LIB_VERSION 0x020300 = 2.3,
// RTMP_FEATURE_WRITE 0x10 publish-not-play); spelled here so the
// constants are auditable against third_party/rtmpdump, byte-identical.
#define RTMP_LIB_VERSION_U 0x020300
#define RTMP_FEATURE_WRITE_U 0x10

// ADDRESS: FIRMWAREEXE 0x0024bb14
// SYMBOL: RTMP_LibVersion
int RTMP_LibVersion(void)
{
    return RTMP_LIB_VERSION_U;
}

// ADDRESS: FIRMWAREEXE 0x0024bc40
// SYMBOL: RTMP_EnableWrite
void RTMP_EnableWrite(RTMP *r)
{
    r->Link.protocol |= RTMP_FEATURE_WRITE_U;
}

// ADDRESS: FIRMWAREEXE 0x0024bc50
// SYMBOL: RTMP_GetDuration
double RTMP_GetDuration(RTMP *r)
{
    return r->m_fDuration;
}

// ADDRESS: FIRMWAREEXE 0x0024bc58
// SYMBOL: RTMP_IsConnected
int RTMP_IsConnected(RTMP *r)
{
    return r->m_sb.sb_socket != -1;
}

// ADDRESS: FIRMWAREEXE 0x0024bc64
// SYMBOL: RTMP_Socket
int RTMP_Socket(RTMP *r)
{
    return r->m_sb.sb_socket;
}

// ADDRESS: FIRMWAREEXE 0x0024bc6c
// SYMBOL: RTMP_IsTimedout
int RTMP_IsTimedout(RTMP *r)
{
    return r->m_sb.sb_timedout;
}

// ADDRESS: FIRMWAREEXE 0x0024bc74
// SYMBOL: RTMP_SetBufferMS
void RTMP_SetBufferMS(RTMP *r, int size)
{
    r->m_nBufferMS = size;
}

// Unbound anchor prime: upstream rtmp.c had earlier __assert_fail users,
// so GCC pools __func__ (ldr r3,[pc]) for every handshake helper below
// instead of movw/movt .LANCHOR0 for the first user. This never-bound
// definition recreates that TU state; it has no firmwareExe VA.
void __rtmp_anchor_prime(void)
{
    __assert_fail("prime", "prime.h", 1, __func__);
}

// ADDRESS: FIRMWAREEXE 0x0024b588
// SYMBOL: GetDHOffset2
unsigned int GetDHOffset2(uint8_t *handshake, unsigned int len)
{
    unsigned int offset = 0;
    if (!(1536 <= len))
        __assert_fail("1536 <= len", "../source/librtmp/handshake.h", 153,
                      __func__);
    offset += handshake[768];
    offset += handshake[769];
    offset += handshake[770];
    offset += handshake[771];
    return (offset % 632) + 8;
}

// ADDRESS: FIRMWAREEXE 0x0024b5e0
// SYMBOL: GetDHOffset1
unsigned int GetDHOffset1(uint8_t *handshake, unsigned int len)
{
    unsigned int offset = 0;
    if (!(1536 <= len))
        __assert_fail("1536 <= len", "../source/librtmp/handshake.h", 209,
                      __func__);
    offset += handshake[1532];
    offset += handshake[1533];
    offset += handshake[1534];
    offset += handshake[1535];
    return (offset % 632) + 772;
}

// ADDRESS: FIRMWAREEXE 0x0024b63c
// SYMBOL: GetDigestOffset1
unsigned int GetDigestOffset1(uint8_t *handshake, unsigned int len)
{
    unsigned int offset = 0;
    if (!(12 <= len))
        __assert_fail("12 <= len", "../source/librtmp/handshake.h", 238,
                      __func__);
    offset += handshake[8];
    offset += handshake[9];
    offset += handshake[10];
    offset += handshake[11];
    return (offset % 728) + 12;
}

// firmwareExe .symtab: RTMP_TLS_ctx @0x724dc8 OBJECT GLOBAL sec26
// (.bss) size 4; RTMP_TLS_Init @0x24bb21 FUNC (Thumb, even addr
// 0x24bb20) GLOBAL sec13 (.text) size 58; RTMP_TLS_AllocServerContext
// @0x24bb5c (80B), RTMP_TLS_FreeServerContext @0x24bbac (4B). The
// 4B .bss OBJECT is a single SSL_CTX* (Init stores the ctx
// pointer there, str r0,[r4] @0x24bb4a; Alloc loads it
// @0x24bb6a and never stores; Free forwards its argument to
// SSL_CTX_free; cf.
// lib_batch7_rtmp.c SSL_CTX_free(void*) sibling spelling). void*
// in C would be the same 4B slot, but SSL_CTX* states the real
// type and keeps RTMP_Init's NULL-test relocs identical (4 relocs
// verified). Incomplete SSL_CTX: only pointer identity is used.
typedef struct ssl_ctx_st SSL_CTX;
extern SSL_CTX *RTMP_TLS_ctx;
_Static_assert(sizeof(RTMP_TLS_ctx) == 4, "RTMP_TLS_ctx .bss size 4");
extern void RTMP_TLS_Init(void);

// ADDRESS: FIRMWAREEXE 0x0024bbc0
// SYMBOL: RTMP_Init
void RTMP_Init(RTMP *r)
{
    if (RTMP_TLS_ctx == NULL)
        RTMP_TLS_Init();
    memset(r, 0, sizeof(RTMP));
    r->m_fAudioCodecs = 3191.0;
    r->m_nClientBW = 2500000;
    r->m_nServerBW = 2500000;
    r->m_sb.sb_socket = -1;
    r->m_inChunkSize = 128;
    r->m_outChunkSize = 128;
    r->m_nBufferMS = 30000;
    r->m_nClientBW2 = 2;
    r->m_fVideoCodecs = 252.0;
    r->Link.timeout = 30;
    r->Link.swfAge = 30;
}

