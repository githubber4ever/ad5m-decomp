#include <stdint.h>
#include <stddef.h>
#include <memory>

// TU layout: ffsdk::Singleton<CameraFacade>::instance (0x00060998) +
// MainWindow::startOpenShotPicture (0x000457d4) / startCamera (0x00055754),
// all -O2 (rebrew-functions.toml). Not one original TU: VAs are disjoint
// (MainWindow cluster lives in main_window.cpp; do not merge further
// without the reference binary). Kept as the Singleton<CameraFacade>
// instantiation cluster that the two MainWindow methods call into.

namespace ffsdk {

class Mutex {
public:
    uint8_t pad[0x18];
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};

template <typename T>
class Singleton {
public:
    static T *instance()
    {
        if (!s_instance) {
            MutexLocker locker(&s_mutex);
            if (!s_instance) {
                s_instance.reset(new T());
            }
        }
        return s_instance.get();
    }

    static Mutex s_mutex;
    static std::unique_ptr<T> s_instance;
};

} // namespace ffsdk

enum dev_action_t {
    DEV_ADD = 0
};

class CameraFacade {
public:
    uint8_t pad[0x9c];
    CameraFacade();
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CameraFacade(); // D1 at +0x0c, D0 at +0x10
    void startShotPictureThread();
};

// 0x00060998 (ffsdk::Singleton<CameraFacade>::instance; explicit
// instantiation is not a definition, so no ADDRESS anchor here -
// anchor lives in rebrew-functions.toml)
template CameraFacade *ffsdk::Singleton<CameraFacade>::instance();

class Config {
public:
    bool getCameraStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class MainWindow {
public:
    void openCamera();
    void slot_cameraNotifyEvent(dev_action_t act);
    void startOpenShotPicture();
    void startCamera();
};

// ADDRESS: FIRMWAREEXE 0x000457d4
// SYMBOL: _ZN10MainWindow20startOpenShotPictureEv
void MainWindow::startOpenShotPicture()
{
    ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
}

// ADDRESS: FIRMWAREEXE 0x00055754
// SYMBOL: _ZN10MainWindow11startCameraEv
void MainWindow::startCamera()
{
    if (getConfigFile()->configFile()->getCameraStatus()) {
        openCamera();
    }
    ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
    slot_cameraNotifyEvent(DEV_ADD);
}
