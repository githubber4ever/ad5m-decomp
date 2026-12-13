#include <stdint.h>
#include <stddef.h>
#include <memory>

namespace ffsdk {

class Mutex {
public:
    uint8_t pad[0x18];
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};

} // namespace ffsdk

class FanRunInfo {
public:
    uint8_t pad[12];
    ffsdk::Mutex m_mutex;
    FanRunInfo();
    ~FanRunInfo();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const {
        destroy(p);
    }
};
} // namespace std

namespace ffsdk {

template <typename T>
class Singleton {
public:
    static Mutex s_mutex;
    static std::unique_ptr<T> s_instance;
    static T *instance();
};

template <typename T>
Mutex Singleton<T>::s_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::s_instance;

} // namespace ffsdk

// ADDRESS: FIRMWAREEXE 0x000cc92c
// SYMBOL: _ZN5ffsdk9SingletonI10FanRunInfoE8instanceEv
template <>
FanRunInfo *ffsdk::Singleton<FanRunInfo>::instance()
{
    if (!ffsdk::Singleton<FanRunInfo>::s_instance) {
        ffsdk::MutexLocker locker(&ffsdk::Singleton<FanRunInfo>::s_mutex);
        if (!ffsdk::Singleton<FanRunInfo>::s_instance) {
            ffsdk::Singleton<FanRunInfo>::s_instance.reset(new FanRunInfo());
        }
    }
    return ffsdk::Singleton<FanRunInfo>::s_instance.get();
}
