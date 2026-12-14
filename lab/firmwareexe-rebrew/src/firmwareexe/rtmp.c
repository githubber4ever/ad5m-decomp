#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
extern void __assert_fail(const char *, const char *, unsigned int, const char *);

// TU layout: librtmp rtmp.c subset -O2 (handshake.h helpers
// GetDigestOffset/GetDHOffset* + RTMP_* accessors). ADDRESS order is
// deliberately non-monotonic: GetDigestOffset2 0x24b134 leads, the
// RTMPPacket/RTMP accessors follow 0x24bab0.., then the __assert_fail
// anchor prime recreates stock .rodata pooling for the handshake
// helpers at 0x24b588..0x24b63c, with RTMP_Init 0x24bbc0 last.
// Do not VA-sort across the anchor prime -- the __func__ pool order
// (and thus EXACT/RELOC) regresses.

// RTMPPacket layout is byte-identical in lib_batch7_rtmp.c (the other TU
// defining this type); both use the same field order. 32-bit offsets:
//   +0x00 m_headerType       +0x08 m_nTimeStamp
//   +0x01 m_packetType       +0x0c m_nInfoField2
//   +0x02 m_hasAbsTimestamp  +0x10 m_nBodySize
//   +0x03 (implicit pad)     +0x14 m_nBytesRead
//   +0x04 m_nChannel         +0x18 m_chunk
//                            +0x1c m_body              sizeof = 0x20
typedef struct RTMPPacket {
    uint8_t m_headerType;       // +0x00
    uint8_t m_packetType;       // +0x01
    uint8_t m_hasAbsTimestamp;  // +0x02
    int m_nChannel;             // +0x04 (0x03 is alignment pad)
    uint32_t m_nTimeStamp;      // +0x08
    int32_t m_nInfoField2;      // +0x0c
    uint32_t m_nBodySize;       // +0x10
    uint32_t m_nBytesRead;      // +0x14
    void *m_chunk;              // +0x18
    char *m_body;               // +0x1c
} RTMPPacket;

// RTMP layout used by this TU. Verified pads sum to the commented offsets:
//   +0x14 m_nBufferMS        +0xe0 m_sb_socket (RTMPSockBuf field, inlined
//   +0x70 m_fDuration         here rather than modelled as a sub-struct)
//   +0x40ec m_sb_timedout    +0x4188 m_link_protocol (Link.protocol)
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
    uint8_t pad0[0x0c];
    int m_nBufferMS;            // +0x14
    uint8_t pad1[0x14];
    int m_nServerBW;            // +0x2c (RTMP_Init stores 2500000)
    int m_nClientBW;            // +0x30 (RTMP_Init stores 2500000)
    uint8_t m_nClientBW2;       // +0x34 (RTMP_Init stores 2 @0x24bc1e)
    uint8_t pad1b[0x23];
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
    uint8_t pad2[0x68];
    // RTMPSockBuf sb_socket @+0xe0 (lib_batch7_rtmp.c RTMPSockBuf;
    // inlined here, see header). sb_timedout @+0x40ec is the
    // RTMPSockBuf sb_buf[16384] tail slot (SockBuf @+0xe0:
    // socket/size/start + buf[16384] -> timedout @+0x400c rel).
    int m_sb_socket;            // +0xe0 (RTMPSockBuf sb_socket)
    uint8_t pad3[0x4008];
    int m_sb_timedout;          // +0x40ec (RTMPSockBuf sb_timedout)
    uint8_t pad4[0x94];
    // RTMP_LNK tail @+0x40f4 (lib_batch7_rtmp.c RTMP_LNK, upstream
    // rtmp.h): swfAge @Link+0x90, protocol @Link+0x94, timeout
    // @Link+0x98. Stock RTMP_Init stores 30 @+0x4184/+0x418c; the
    // former m_link_timeout1/m_link_protocol/m_link_timeout2 names
    // are replaced by the upstream Link field names.
    int m_link_swfAge;          // +0x4184 (Link.swfAge; RTMP_Init stores 30)
    int m_link_protocol;        // +0x4188 (Link.protocol)
    int m_link_timeout;         // +0x418c (Link.timeout; RTMP_Init stores 30)
    uint8_t pad5[0x41f8 - 0x4190];
} RTMP;

_Static_assert(sizeof(RTMP) == 0x41f8, "RTMP size must match RTMP_Init memset extent");

// ADDRESS: FIRMWAREEXE 0x0024b134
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
int RTMP_LibVersion(void)
{
    return RTMP_LIB_VERSION_U;
}

// ADDRESS: FIRMWAREEXE 0x0024bc40
void RTMP_EnableWrite(RTMP *r)
{
    r->m_link_protocol |= RTMP_FEATURE_WRITE_U;
}

// ADDRESS: FIRMWAREEXE 0x0024bc50
double RTMP_GetDuration(RTMP *r)
{
    return r->m_fDuration;
}

// ADDRESS: FIRMWAREEXE 0x0024bc58
int RTMP_IsConnected(RTMP *r)
{
    return r->m_sb_socket != -1;
}

// ADDRESS: FIRMWAREEXE 0x0024bc64
int RTMP_Socket(RTMP *r)
{
    return r->m_sb_socket;
}

// ADDRESS: FIRMWAREEXE 0x0024bc6c
int RTMP_IsTimedout(RTMP *r)
{
    return r->m_sb_timedout;
}

// ADDRESS: FIRMWAREEXE 0x0024bc74
void RTMP_SetBufferMS(RTMP *r, int size)
{
    r->m_nBufferMS = size;
}

// Unbound anchor prime: upstream rtmp.c had earlier __assert_fail users,
// so GCC pools __func__ (ldr r3,[pc]) for every handshake helper below
// instead of movw/movt .LANCHOR0 for the first user. This never-bound
// definition recreates that TU state; it has no firmwareExe VA.
void __rtmp_anchor_prime(void) { __assert_fail("prime", "prime.h", 1, __func__); }

// ADDRESS: FIRMWAREEXE 0x0024b588
unsigned int GetDHOffset2(uint8_t *handshake, unsigned int len)
{
    unsigned int offset = 0;
    if (!(1536 <= len))
        __assert_fail("1536 <= len", "../source/librtmp/handshake.h", 153, __func__);
    offset += handshake[768];
    offset += handshake[769];
    offset += handshake[770];
    offset += handshake[771];
    return (offset % 632) + 8;
}

// ADDRESS: FIRMWAREEXE 0x0024b5e0
unsigned int GetDHOffset1(uint8_t *handshake, unsigned int len)
{
    unsigned int offset = 0;
    if (!(1536 <= len))
        __assert_fail("1536 <= len", "../source/librtmp/handshake.h", 209, __func__);
    offset += handshake[1532];
    offset += handshake[1533];
    offset += handshake[1534];
    offset += handshake[1535];
    return (offset % 632) + 772;
}

// ADDRESS: FIRMWAREEXE 0x0024b63c
unsigned int GetDigestOffset1(uint8_t *handshake, unsigned int len)
{
    unsigned int offset = 0;
    if (!(12 <= len))
        __assert_fail("12 <= len", "../source/librtmp/handshake.h", 238, __func__);
    offset += handshake[8];
    offset += handshake[9];
    offset += handshake[10];
    offset += handshake[11];
    return (offset % 728) + 12;
}

// firmwareExe .symtab: RTMP_TLS_ctx @0x724dc8 OBJECT GLOBAL sec26
// (.bss) size 4; RTMP_TLS_Init @0x24bb21 FUNC (Thumb, even addr 0x24bb20) GLOBAL sec13 (.text)
// size 58. void* is the 4B ARM32 pointer spelling; this TU only
// NULL-tests the ctx before RTMP_Init, so the pointee type is not
// observable in this TU codegen (RTMP_Init 4 relocs verified).
extern void *RTMP_TLS_ctx;
extern void RTMP_TLS_Init(void);

// ADDRESS: FIRMWAREEXE 0x0024bbc0
void RTMP_Init(RTMP *r)
{
    if (RTMP_TLS_ctx == NULL)
        RTMP_TLS_Init();
    memset(r, 0, sizeof(RTMP));
    r->m_fAudioCodecs = 3191.0;
    r->m_nClientBW = 2500000;
    r->m_nServerBW = 2500000;
    r->m_sb_socket = -1;
    r->m_inChunkSize = 128;
    r->m_outChunkSize = 128;
    r->m_nBufferMS = 30000;
    r->m_nClientBW2 = 2;
    r->m_fVideoCodecs = 252.0;
    r->m_link_timeout = 30;
    r->m_link_swfAge = 30;
}

