#include <stdint.h>
#include <stddef.h>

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
//   +0x40ec m_sb_timedout    +0x4188 m_link_protocol
// lib_batch7_rtmp.c (the other TU defining RTMP/RTMPSockBuf) accesses the
// same +0x14 slot as m_nClientBW2 (RTMP_UpdateBufferMS), modelled at its
// own offset there. Both offsets are byte-verified (EXACT/RELOC in
// rebrew-functions.toml), so the slot is shared but the two names cannot
// both denote distinct upstream fields; do not "sync" this TU by renaming
// m_nBufferMS to match. This TU's struct also ends at +0x418c, short of
// lib_batch7_rtmp.c's 0x41f8 tail; harmless here (no sizeof/alloc use),
// but this TU must not allocate an RTMP.
typedef struct RTMP {
    uint8_t pad0[0x14];
    int m_nBufferMS;            // +0x14
    uint8_t pad1[0x58];
    double m_fDuration;         // +0x70
    uint8_t pad2[0x68];
    int m_sb_socket;            // +0xe0
    uint8_t pad3[0x4008];
    int m_sb_timedout;          // +0x40ec
    uint8_t pad4[0x98];
    int m_link_protocol;        // +0x4188
} RTMP;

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

// ADDRESS: FIRMWAREEXE 0x0024bb14
int RTMP_LibVersion(void)
{
    return 0x020300;
}

// ADDRESS: FIRMWAREEXE 0x0024bc40
void RTMP_EnableWrite(RTMP *r)
{
    r->m_link_protocol |= 0x10;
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
