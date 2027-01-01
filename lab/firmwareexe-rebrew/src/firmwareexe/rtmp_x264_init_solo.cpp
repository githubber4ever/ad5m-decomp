// Draft for 0x00229ea8 _ZN11RTMPControl8X264InitEv (3,240 B)
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rtmp_rodata_anchor() { return __func__; }

struct RTMPPacket {
    uint8_t m_pad[1074];
};

struct x264_nal_t {
    int i_ref_idc;     // +0x00
    int i_type;        // +0x04
    int b_long_startcode; // +0x08
    int i_first_mb;    // +0x0c
    int i_last_mb;     // +0x10
    int i_payload;     // +0x14
    uint8_t *p_payload;// +0x18
    int i_padding;     // +0x1c
};

struct x264_picture_t {
    uint8_t m_pad0[0x10];
    int64_t i_pts;           // +0x10 (this + 0x388)
    uint8_t m_pad1[0x3c - 0x18];
    unsigned char *plane[3]; // +0x3c..+0x44
    uint8_t m_pad2[0xc0 - 0x48];
};

struct x264_param_t {
    uint8_t p0[0x04];
    int f_04;            // +0x04 -> this+0x1c
    uint8_t p1[0x18 - 0x08];
    int f_18;            // +0x18 -> this+0x30
    int i_width;         // +0x1c -> this+0x34
    int i_height;        // +0x20 -> this+0x38
    int f_24;            // +0x24 -> this+0x3c
    uint8_t p2[0x2c - 0x28];
    int f_2c;            // +0x2c -> this+0x44
    uint8_t p3[0x60 - 0x30];
    int i_keyint_max;    // +0x60 -> this+0x78
    int f_64;            // +0x64 -> this+0x7c
    uint8_t p4[0x70 - 0x68];
    int f_70;            // +0x70 -> this+0x88
    int f_74;            // +0x74 -> this+0x8c
    uint8_t p5[0x7c - 0x78];
    int f_7c;            // +0x7c -> this+0x94
    int f_80;            // +0x80 -> this+0x98
    uint8_t p6[0x270 - 0x84];
    int i_rc_method;     // +0x270 -> this+0x288
    uint8_t p7[0x284 - 0x274];
    int i_bitrate;       // +0x284 -> this+0x29c
    uint8_t p8[0x294 - 0x288];
    int i_vbv_max_bitrate; // +0x294 -> this+0x2ac
    int i_vbv_buffer_size; // +0x298 -> this+0x2b0
    uint8_t p9[0x2b8 - 0x29c];
    int f_2b8;           // +0x2b8 -> this+0x2d0
    uint8_t p10[0x2fc - 0x2bc];
    int f_2fc;           // +0x2fc -> this+0x314
    int f_300;           // +0x300 -> this+0x318
    uint8_t p11[0x310 - 0x304];
    int i_fps_num;       // +0x310 -> this+0x328
    int i_fps_den;       // +0x314 -> this+0x32c
    int i_timebase_num;  // +0x318 -> this+0x330
    int i_timebase_den;  // +0x31c -> this+0x334
    uint8_t p12[0x35c - 0x320];
};

extern "C" {
void x264_param_default(x264_param_t *);
int x264_param_default_preset(x264_param_t *, const char *, const char *);
void *x264_encoder_open_148(x264_param_t *);
void x264_encoder_close(void *);
int x264_encoder_headers(void *, x264_nal_t **, int *);
void x264_picture_init(x264_picture_t *);
int x264_picture_alloc(x264_picture_t *, int, int, int);
int RTMPPacket_Alloc(RTMPPacket *, uint32_t);
}

class RTMPControl : public QObject {
public:
    QString m_streamUrl;       // +0x08
    QByteArray m_data_c;       // +0x0c
    uint32_t m_field_10;       // +0x10
    uint32_t m_field_14;       // +0x14
    x264_param_t m_param;      // +0x18..+0x373
    x264_nal_t *m_nal;         // +0x374
    x264_picture_t m_pic;      // +0x378..+0x437
    void *m_x264Encoder;       // +0x438
    uint8_t m_pad2a[0x04];     // +0x43c
    uint8_t *m_sps;            // +0x440
    uint8_t *m_pps;            // +0x444
    int m_spsLen;              // +0x448
    int m_ppsLen;              // +0x44c
    uint8_t m_pad2b[0x04];     // +0x450
    bool m_encodeFlag;         // +0x454
    bool m_isConnect;          // +0x455
    uint8_t m_pad3[2];
    QMutex m_mutex;            // +0x458
    uint8_t m_pad_tail[0x04];  // +0x45c
    void *m_ptr460;            // +0x460
    void *m_ptr464;            // +0x464
    void *m_ptr468;            // +0x468
    void *m_ptr46c;            // +0x46c
    RTMPPacket *m_sps_packet;  // +0x470

    int initMjpeg();
    void X264Release();
    int X264Init();
};

int RTMPControl::X264Init() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    if (m_x264Encoder != NULL) {
        x264_encoder_close(m_x264Encoder);
        m_x264Encoder = NULL;
    }
    if (m_sps_packet != NULL) {
        free(m_sps_packet);
        m_sps_packet = NULL;
    }

    x264_param_default(&m_param);
    x264_param_default_preset(&m_param, "ultrafast", "zerolatency");
    m_param.i_bitrate = 512;
    m_param.i_vbv_max_bitrate = 512;
    m_param.i_vbv_buffer_size = 512;
    m_param.f_04 = 1;
    m_param.f_300 = 1;
    m_param.f_24 = 1;
    m_param.i_fps_den = 1;
    m_param.i_timebase_num = 1;
    m_param.f_74 = 1;
    m_param.f_18 = 0;
    m_param.f_2c = 0;
    m_param.f_64 = 0;
    m_param.f_2fc = 0;
    m_param.f_70 = 0;
    m_param.f_80 = 0;
    m_param.f_7c = 0;
    m_param.f_2b8 = 0;
    m_param.i_width = 640;
    m_param.i_height = 480;
    m_param.i_keyint_max = 15;
    m_param.i_fps_num = 15;
    m_param.i_timebase_den = 1000;
    m_param.i_rc_method = 2;

    m_x264Encoder = x264_encoder_open_148(&m_param);
    if (m_x264Encoder == NULL) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "x264_encoder_open failed!";
        return -1;
    }

    x264_picture_init(&m_pic);
    if (x264_picture_alloc(&m_pic, 1, 640, 480) < 0) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "x264_picture_alloc failed!";
        x264_encoder_close(m_x264Encoder);
        m_x264Encoder = NULL;
        return -1;
    }

    m_pic.i_pts = 0;
    int i_nal = 0;
    x264_encoder_headers(m_x264Encoder, &m_nal, &i_nal);
    for (int i = 0; i < i_nal; i++) {
        if (m_nal[i].i_type == 7) {
            if (m_nal[i].i_payload <= 4) {
                qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                            << "SPS data is too short!";
            } else {
                m_sps = (uint8_t *)malloc(m_nal[i].i_payload - 4);
                m_spsLen = m_nal[i].i_payload - 4;
                memcpy(m_sps, m_nal[i].p_payload + 4, m_spsLen);
            }
        } else if (m_nal[i].i_type == 8) {
            if (m_nal[i].i_payload <= 4) {
                qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                            << "PPS data is too short!";
            } else {
                m_pps = (uint8_t *)malloc(m_nal[i].i_payload - 4);
                m_ppsLen = m_nal[i].i_payload - 4;
                memcpy(m_pps, m_nal[i].p_payload + 4, m_ppsLen);
            }
        }
    }

    m_sps_packet = (RTMPPacket *)malloc(sizeof(RTMPPacket));
    if (!m_sps_packet) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "m_sps_packet malloc failed!";
        return -1;
    }
    RTMPPacket_Alloc(m_sps_packet, 1024);

    if (initMjpeg() < 0) {
        X264Release();
        return -1;
    }

    sleep(1);
    m_mutex.lock();
    m_isConnect = true;
    m_mutex.unlock();
    return 0;
}
