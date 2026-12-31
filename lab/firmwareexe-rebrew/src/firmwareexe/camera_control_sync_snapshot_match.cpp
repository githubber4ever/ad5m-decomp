#include <pthread.h>
#include <stdint.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
    uint8_t pad00[0x18];
};
} // namespace ffsdk

struct global_control_camera {
    int f00;
    int f04;
    int f08;
    pthread_mutex_t m0c;
    pthread_mutex_t m24;
    uint8_t pad3c[0x40 - 0x3c];
    pthread_cond_t c40;
    uint8_t pad70[0x78 - 0x70];
};

class InputCamera : public QObject {
public:
    uint8_t pad08[0x3a4 - 0x08];
    void setSnapShot(bool flag);
    bool getSnapShot();
};

class OutputHttp {
public:
    uint8_t pad00[0x20];
};

class CameraControl : public QObject {
public:
    QString m_rtmpUrl;              // +0x08
    uint8_t pad0c[0x10 - 0x0c];
    global_control_camera m_cam;    // +0x10
    InputCamera *m_inputCamera;     // +0x88
    OutputHttp *m_outputHttp;       // +0x8c
    ffsdk::Mutex m_mutex90;         // +0x90
    QString m_strA8;                // +0xa8
    bool m_suspended;               // +0xac
    uint8_t padad[0xb0 - 0xad];
    ffsdk::Mutex m_suspendMutex;    // +0xb0

    bool isSuspended() {
        m_suspendMutex.lock();
        bool b = m_suspended;
        m_suspendMutex.unlock();
        return b;
    }

    int syncCreateSnapShot();
};

static const char *__attribute__((used)) s_rodata_anchor_ccss() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x00230b64
// SYMBOL: _ZN13CameraControl18syncCreateSnapShotEv
int CameraControl::syncCreateSnapShot()
{
    int ret = 0;
    bool susp = isSuspended();
    if (susp)
        return ret;
    if (m_inputCamera) {
        m_inputCamera->setSnapShot(true);
        for (int retries = 30; retries != 0; --retries) {
            usleep(200000);
            if (isSuspended()) {
                ret = 0;
                goto cleanup;
            }
            if (!m_inputCamera) {
                ret = 0;
                goto cleanup;
            }
            ret = m_inputCamera->getSnapShot();
            if (!ret) {
                sync();
                goto cleanup;
            }
        }
        qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__
                    << " getSnapShot timeOut : " << m_inputCamera->getSnapShot();
        ret = -1;
cleanup:
        m_inputCamera->setSnapShot(false);
    }
    return ret;
}
