#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
extern void __assert_fail(const char *, const char *, unsigned int,
                          const char *);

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
    void *m_methodCalls;        // +0x40 (upstream RTMP_METHOD*; 4B slot)
    int m_channelsAllocatedIn;  // +0x44
    int m_channelsAllocatedOut; // +0x48
    void *m_vecChannelsIn;      // +0x4c (upstream RTMPPacket**; 4B slot)
    void *m_vecChannelsOut;     // +0x50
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
    // +0x78..+0xe0 carved per canonical lib_batch7_rtmp.c RTMP
    // (m_msgCounter/m_polling/m_resplen/m_unackd + m_clientID AVal
    // 8B @+0x88, m_read 48B @+0x90, m_write 32B @+0xc0). m_read/
    // m_write sub-struct types are not spelled here (this TU touches
    // only m_sb_socket/m_sb_timedout inside m_sb); byte spans only,
    // so offsets of every accessed slot are unchanged.
    int m_msgCounter;           // +0x78
    int m_polling;              // +0x7c
    int m_resplen;              // +0x80
    int m_unackd;               // +0x84
    uint8_t m_clientID[8];      // +0x88 (upstream AVal: av_val+av_len)
    uint8_t m_read[48];         // +0x90 (upstream RTMP_READ)
    uint8_t m_write[32];        // +0xc0 (upstream RTMPPacket)
    // RTMPSockBuf m_sb @+0xe0 (lib_batch7_rtmp.c RTMPSockBuf:
    // sb_socket/sb_size/sb_start/sb_buf[16384]/sb_timedout/sb_ssl;
    // inlined here, see header). sb_timedout @+0x40ec is the
    // sb_buf[16384] tail slot (SockBuf @+0xe0: socket/size/start +
    // buf[16384] -> timedout @+0x400c rel). Fields carved with
    // canonical names; byte spans identical to the former pads.
    int m_sb_socket;            // +0xe0 (m_sb.sb_socket)
    int m_sb_size;              // +0xe4 (m_sb.sb_size)
    char *m_sb_start;           // +0xe8 (m_sb.sb_start)
    char m_sb_buf[16384];       // +0xec (m_sb.sb_buf)
    int m_sb_timedout;          // +0x40ec (m_sb.sb_timedout)
    void *m_sb_ssl;             // +0x40f0 (m_sb.sb_ssl)
    // Link head @+0x40f4..+0x4184 (lib_batch7_rtmp.c RTMP_LNK,
    // upstream rtmp.h): 15 AVal strings @Link+0x00..+0x78
    // (hostname/sockshost/playpath0/playpath/tcUrl/swfUrl/pageUrl/
    // app/auth/flashVer/subscribepath/usherToken/token/pubUser/
    // pubPasswd), AMFObject extras @Link+0x78, edepth/seekTime/
    // stopTime/lFlags @Link+0x80..+0x90. No accessor in this TU
    // touches the head, so it stays one byte span (named per
    // upstream, not subdivided without a caller here).
    uint8_t m_link_head[0x4184 - 0x40f4]; // Link+0x00..+0x90
    // RTMP_LNK tail @+0x40f4 (lib_batch7_rtmp.c RTMP_LNK, upstream
    // rtmp.h): swfAge @Link+0x90, protocol @Link+0x94, timeout
    // @Link+0x98. Stock RTMP_Init stores 30 @+0x4184/+0x418c; the
    // former m_link_timeout1/m_link_protocol/m_link_timeout2 names
    // are replaced by the upstream Link field names.
    int m_link_swfAge;          // +0x4184 (Link.swfAge; RTMP_Init stores 30)
    int m_link_protocol;        // +0x4188 (Link.protocol)
    int m_link_timeout;         // +0x418c (Link.timeout; RTMP_Init stores 30)
    // Link tail @+0x4190..+0x41f8 (lib_batch7_rtmp.c RTMP_LNK
    // crypto tail @Link+0x9c..: pFlags @Link+0x9c (+0x4190),
    // socksport/port @Link+0xa0/+0xa2, dh/rc4keyIn/rc4keyOut
    // @Link+0xa4.., SWFSize, SWFHash, SWFVerificationResponse).
    // RTMP_Init touches only through Link.timeout @+0x418c, so the
    // tail stays one byte span to sizeof 0x41f8.
    uint8_t link_tail[0x41f8 - 0x4190]; // Link+0x9c..0x104
} RTMP;

_Static_assert(sizeof(RTMP) == 0x41f8,
               "RTMP size must match RTMP_Init memset extent");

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
    r->m_link_protocol |= RTMP_FEATURE_WRITE_U;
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
    return r->m_sb_socket != -1;
}

// ADDRESS: FIRMWAREEXE 0x0024bc64
// SYMBOL: RTMP_Socket
int RTMP_Socket(RTMP *r)
{
    return r->m_sb_socket;
}

// ADDRESS: FIRMWAREEXE 0x0024bc6c
// SYMBOL: RTMP_IsTimedout
int RTMP_IsTimedout(RTMP *r)
{
    return r->m_sb_timedout;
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
// SYMBOL: _GetDHOffset2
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
// SYMBOL: _GetDHOffset1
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
// SYMBOL: _GetDigestOffset1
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
// @0x24bb5c, RTMP_TLS_FreeServerContext @0x24bbac. SSL_CTX* is the
// upstream librtmp TLS ctx type (RTMP_TLS_AllocServerContext returns
// SSL_CTX*, lib_batch7_rtmp.c RTMP_TLS_FreeServerContext takes the
// same ctx); 4B OBJECT in .bss matches one ARM32 pointer. This TU
// only NULL-tests the ctx before RTMP_Init (4 relocs verified).
struct SSL_CTX;
extern struct SSL_CTX *RTMP_TLS_ctx;
extern void RTMP_TLS_Init(void);

// ADDRESS: FIRMWAREEXE 0x0024bbc0
// SYMBOL: _RTMP_Init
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

