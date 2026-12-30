#include <memory>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QMainWindow>

static const char *__attribute__((used)) s_rodata_anchor_mwso() { return __func__; }

static void __attribute__((used)) _ctx_mutex_unlock(QMutex *m)
{
    m->unlock();
    m->unlock();
    m->unlock();
}

namespace ffsdk {
class Mutex {
    char storage[0x18];

public:
    void lock();
    void unlock();
};

class MutexLocker {
    Mutex *mutex;

public:
    MutexLocker(Mutex *);
    ~MutexLocker();
};

template <typename T>
class Singleton {
public:
    static T *getInstance()
    {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance)
                m_instance.reset(new T());
        }
        return m_instance.get();
    }

    static T *instance();

private:
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};
} // namespace ffsdk

class CameraFacade : public QObject {
    char reserved[0xa0 - sizeof(QObject)];

public:
    CameraFacade();
    virtual ~CameraFacade();
    bool getCameraRunning();
    int openCamera();
    void setRtmpStreamStatus(bool status);
};

class RTMPControl : public QObject {
    char reserved[0x478 - sizeof(QObject)];

public:
    RTMPControl();
    virtual ~RTMPControl();
    void setStreamUrl(QString url);
    int connectRtmp();
    int X264Init();
};

class MainWindow : public QMainWindow {
    char reserved[0xcc - sizeof(QMainWindow)];
    ffsdk::Mutex m_facadeMutex;
    char reservedE4[0x158 - 0xe4];
    bool m_videoOpen;
    QString m_pushUrl;
    char reserved160[8];
    QMutex m_pushUrlMutex;
    RTMPControl *m_rtmpControl;

public:
    int doFacadeOpenStreamer();
    void emitFacadeOpenFinish(bool success);
};

// Logging inlining and exception cleanup still differ.
// UNPROMOTED: FIRMWAREEXE 0x0004fe30
// UNPROMOTED_SYMBOL: _ZN10MainWindow20doFacadeOpenStreamerEv
int MainWindow::doFacadeOpenStreamer()
{
    m_facadeMutex.lock();
    qDebug() << "../source/mainWindow.cpp" << __func__ << " start";

    const bool running = ffsdk::Singleton<CameraFacade>::getInstance()->getCameraRunning();
    qDebug() << "../source/mainWindow.cpp" << __func__ << "running: " << running;
    if (!running && ffsdk::Singleton<CameraFacade>::instance()->openCamera() < 0) {
        emitFacadeOpenFinish(false);
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(false);
        qDebug() << "../source/mainWindow.cpp" << __func__ << "openCamera error";
        m_facadeMutex.unlock();
        return -1;
    }

    if (m_videoOpen) {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "m_videoOpen: " << m_videoOpen << " will return";
        m_facadeMutex.unlock();
        return 0;
    }

    QString url;
    {
        QMutexLocker locker(&m_pushUrlMutex);
        url = m_pushUrl;
    }

    if (url.isEmpty()) {
        qCritical() << __func__ << 2291 << "push url empty, abort";
        m_facadeMutex.unlock();
        return -1;
    }

    int result;
    for (int attempts = 5; attempts != 0; --attempts) {
        m_rtmpControl = new RTMPControl();
        m_rtmpControl->setStreamUrl(url);
        result = m_rtmpControl->connectRtmp();
        if (result >= 0) {
            m_rtmpControl->X264Init();
            m_videoOpen = true;
            break;
        }

        delete m_rtmpControl;
        m_rtmpControl = 0;
        m_videoOpen = false;
        sleep(1);
    }

    if (m_videoOpen) {
        emitFacadeOpenFinish(true);
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(true);
    } else {
        emitFacadeOpenFinish(false);
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(false);
    }
    sleep(3);
    qDebug() << "../source/mainWindow.cpp" << __func__ << " end";
    m_facadeMutex.unlock();
    return result;
}
