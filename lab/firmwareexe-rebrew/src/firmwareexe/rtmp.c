#include <stdint.h>
#include <stddef.h>

typedef struct RTMPPacket {
    uint8_t m_headerType;
    uint8_t m_packetType;
    uint8_t m_hasAbsTimestamp;
    int m_nChannel;
    uint32_t m_nTimeStamp;
    int32_t m_nInfoField2;
    uint32_t m_nBodySize;
    uint32_t m_nBytesRead;
    void *m_chunk;
    char *m_body;
} RTMPPacket;

typedef struct RTMP {
    uint8_t pad0[0x14];
    int m_nBufferMS;
    uint8_t pad1[0x58];
    double m_fDuration;
    uint8_t pad2[0x68];
    int m_sb_socket;
    uint8_t pad3[0x4008];
    int m_sb_timedout;      // +0x40ec
    uint8_t pad4[0x98];
    int m_link_protocol;    // +0x4188
} RTMP;

// ADDRESS: FIRMWAREEXE 0x0024b134
unsigned int GetDigestOffset2(uint8_t *handshake, unsigned int len)
{
    unsigned int offset = 0;
    uint8_t *ptr = handshake + 772;
    (void)len;
    offset += (*ptr);
    ptr++;
    offset += (*ptr);
    ptr++;
    offset += (*ptr);
    ptr++;
    offset += (*ptr);
    return (offset % 728) + 776;
}

// ADDRESS: FIRMWAREEXE 0x0024bab0
void RTMPPacket_Reset(RTMPPacket *p)
{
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
