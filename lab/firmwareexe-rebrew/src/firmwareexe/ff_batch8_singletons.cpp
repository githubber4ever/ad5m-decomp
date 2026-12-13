#include <stdint.h>
#include <stddef.h>
#include <memory>

namespace ffsdk {

class Mutex {
public:
    // Single pthread_mutex_t (0x18 on ARM32) per ff_batch9_dtors_extra.cpp.
    uint8_t m_mutex[0x18];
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

// Canonical head cross-checked across TUs (sizeof stays 0xa0, vtable unchanged):
//   +0x04 d_ptr-equivalent (m_dptr in ff_batch8_final_o2.cpp, QObject base in final_o2 TUs)
//   +0x08 six ffsdk::Mutex (0x18 each) +0x98 flag/running +0x9c control/camera ptr
// This TU only news CameraFacade and calls startShotPictureThread(), so the
// intervening members stay as one opaque span — offsets above are evidence.
class CameraFacade {
public:
    void *m_dptr;        // +0x04
    uint8_t pad[0x98];   // +0x08..0x9f (control/camera ptr at +0x9c)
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
