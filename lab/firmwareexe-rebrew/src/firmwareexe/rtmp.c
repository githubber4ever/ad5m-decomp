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
} RTMP;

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

// ADDRESS: FIRMWAREEXE 0x0024bc74
void RTMP_SetBufferMS(RTMP *r, int size)
{
    r->m_nBufferMS = size;
}
