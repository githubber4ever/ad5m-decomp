#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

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
    InputCamera(global_control_camera *cam, QObject *parent = 0);
    virtual ~InputCamera();
    virtual void v2();
    virtual void v3();
    virtual void stop();
    int runCamera();
    void stopCamera();
    bool getCameraOpenStatus();
    bool getTransforImageError();
    void setSnapshotDir(const std::string &dir);
    void setSnapShotFileName(const std::string &name);
    void getSnapShotFilePathName(std::string &path);
    void setCameraCaptureWaitTime(int waitTime);
    void setRtmpStreamStatus(bool status);
    void setSnapShot(bool flag);
    bool getSnapShot();
};

class OutputHttp {
public:
    uint8_t pad00[0x20];
    OutputHttp(global_control_camera *cam);
    ~OutputHttp();
    void startHttpServerPthread();
    void stopHttpServerPthread();
    void clearStreamerClient();
};

class CameraControl : public QObject {
public:
    static const QMetaObject staticMetaObject;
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

    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);

    bool isSuspended() {
        m_suspendMutex.lock();
        bool b = m_suspended;
        m_suspendMutex.unlock();
        return b;
    }

    CameraControl();
    ~CameraControl();
    void stopShotnapPicture(bool stop);
    bool getStopShotnapPicture();
    bool getCameraOpenStatus();
    bool getCameraErrorStatus();
    int setSnapshotDir(const std::string &dir);
    int setSnapShotFileName(const std::string &name);
    int getSnapShotFilePathName(std::string &path);
    int setCameraCaptureWaitTime(int waitTime);
    void clearCameraStreamer();
    void destroyInputAndOutputClass();
    int closeCamera();
    int setRtmpStreamStatus(bool status);
    void createInputAndOutputClass();
    void suspendForEncode(bool suspend);
    int openCamera();
    int syncCreateSnapShot();
};

void CameraControl::stopShotnapPicture(bool stop)
{
    m_suspendMutex.lock();
    m_suspended = stop;
    m_suspendMutex.unlock();
}

bool CameraControl::getStopShotnapPicture()
{
    m_suspendMutex.lock();
    bool ret = m_suspended;
    m_suspendMutex.unlock();
    return ret;
}

bool CameraControl::getCameraOpenStatus()
{
    if (m_inputCamera) {
        return m_inputCamera->getCameraOpenStatus();
    }
    return false;
}

bool CameraControl::getCameraErrorStatus()
{
    if (m_inputCamera) {
        return m_inputCamera->getTransforImageError();
    }
    return false;
}

int CameraControl::setSnapshotDir(const std::string &dir)
{
    if (m_inputCamera) {
        m_inputCamera->setSnapshotDir(dir);
    }
    return 0;
}

int CameraControl::setSnapShotFileName(const std::string &name)
{
    if (m_inputCamera) {
        m_inputCamera->setSnapShotFileName(name);
    }
    return 0;
}

int CameraControl::getSnapShotFilePathName(std::string &path)
{
    if (m_inputCamera) {
        m_inputCamera->getSnapShotFilePathName(path);
    }
    return 0;
}

int CameraControl::setCameraCaptureWaitTime(int waitTime)
{
    if (m_inputCamera) {
        m_inputCamera->setCameraCaptureWaitTime(waitTime);
    }
    return 0;
}

void CameraControl::clearCameraStreamer()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << "clearCameraStreamer";
    if (m_inputCamera && m_outputHttp) {
        m_outputHttp->clearStreamerClient();
    }
}

void CameraControl::destroyInputAndOutputClass()
{
    qCritical() << __FUNCTION__ << 225;
    if (m_inputCamera != 0) {
        delete m_inputCamera;
        m_inputCamera = 0;
    }
    if (m_outputHttp != 0) {
        delete m_outputHttp;
        m_outputHttp = 0;
    }
    pthread_mutex_destroy(&m_cam.m24);
    pthread_cond_destroy(&m_cam.c40);
    pthread_mutex_destroy(&m_cam.m0c);
    system("echo 3 > /proc/sys/vm/drop_caches");
}

int CameraControl::closeCamera()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __func__;
    if (m_inputCamera && m_outputHttp) {
        m_outputHttp->stopHttpServerPthread();
        m_inputCamera->stopCamera();
        destroyInputAndOutputClass();
    }
    return 0;
}

CameraControl::~CameraControl()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
}

int CameraControl::setRtmpStreamStatus(bool status)
{
    qDebug() << "../source/videoStreamer/CameraControl.cpp" << __func__ << "isPush: " << status;
    if (m_inputCamera) {
        m_inputCamera->setRtmpStreamStatus(status);
    }
    return 0;
}

void CameraControl::createInputAndOutputClass()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
    m_cam.f00 = 0;
    m_cam.f04 = 0;
    m_cam.f08 = 0;
    pthread_mutex_init(&m_cam.m0c, 0);
    pthread_mutex_init(&m_cam.m24, 0);
    pthread_cond_init(&m_cam.c40, 0);
    m_inputCamera = new InputCamera(&m_cam, 0);
    m_outputHttp = new OutputHttp(&m_cam);
}

void CameraControl::suspendForEncode(bool suspend)
{
    qDebug() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__ << "suspend: " << suspend;
    if (suspend) {
        setRtmpStreamStatus(false);
        m_suspendMutex.lock();
        m_suspended = true;
        m_suspendMutex.unlock();
    } else {
        m_suspendMutex.lock();
        m_suspended = false;
        m_suspendMutex.unlock();
    }
}

CameraControl::CameraControl()
    : QObject(0)
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
    signal(SIGPIPE, SIG_IGN);
    m_inputCamera = 0;
    m_outputHttp = 0;
    m_rtmpUrl = "rtmp://115.231.29.49:2045/Adventurer5M/SNMOMC9900796";
    m_strA8 = "";
    m_suspendMutex.lock();
    m_suspended = false;
    m_suspendMutex.unlock();
}

int CameraControl::openCamera()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
    int ret = 0;
    if (m_inputCamera || m_outputHttp) {
        if (m_inputCamera && m_outputHttp && m_inputCamera->getCameraOpenStatus()) {
            return ret;
        }
        qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__
                    << "residual camera object not truly opened, rebuild";
        destroyInputAndOutputClass();
    }
    if (!m_inputCamera && !m_outputHttp) {
        createInputAndOutputClass();
        ret = m_inputCamera->runCamera();
        if (ret < 0) {
            destroyInputAndOutputClass();
        } else {
            m_outputHttp->startHttpServerPthread();
        }
    }
    return ret;
}

int CameraControl::syncCreateSnapShot()
{
    int ret = 0;
    if (!isSuspended() && m_inputCamera) {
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
