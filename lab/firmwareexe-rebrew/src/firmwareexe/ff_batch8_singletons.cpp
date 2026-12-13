#include <stdint.h>
#include <stddef.h>
#include <memory>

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
    static T *instance();

    static Mutex s_mutex;
    static std::unique_ptr<T> s_instance;
};

template <typename T>
Mutex Singleton<T>::s_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::s_instance;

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

namespace ffsdk {

// ADDRESS: FIRMWAREEXE 0x00060998
// SYMBOL: _ZN5ffsdk9SingletonI12CameraFacadeE8instanceEv
template <>
CameraFacade *Singleton<CameraFacade>::instance()
{
    if (!s_instance) {
        MutexLocker locker(&s_mutex);
        if (!s_instance) {
            s_instance.reset(new CameraFacade());
        }
    }
    return s_instance.get();
}

} // namespace ffsdk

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
void MainWindow::startOpenShotPicture()
{
    ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
}

// ADDRESS: FIRMWAREEXE 0x00055754
void MainWindow::startCamera()
{
    if (getConfigFile()->configFile()->getCameraStatus()) {
        openCamera();
    }
    ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
    slot_cameraNotifyEvent(DEV_ADD);
}
