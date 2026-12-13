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
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
    static T *instance();
};

template <typename T>
Mutex Singleton<T>::m_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

// Static names/offsets verified in firmwareExe .symtab/.bss (sec 26,
// UNIQUE): _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE @0x006a189c sz24
// (= Mutex pad[0x18] above), _ZN5ffsdk9SingletonI10FanRunInfoE10m_instanceE
// @0x006a18b4 sz4 (= unique_ptr sole member); guards _ZGV...7m_mutexE
// @0x006a188c sz4 and _ZGV...10m_instanceE @0x006a1890 sz4; instance()
// _ZN5ffsdk9SingletonI10FanRunInfoE8instanceEv @0x000cc92d sz94 WEAK.
// (asm @0xcc92c loads instance via 0x6a18b4, mutex via 0x6a189c).
template <typename T>
T *Singleton<T>::instance()
{
    if (!Singleton<T>::m_instance) {
        MutexLocker locker(&Singleton<T>::m_mutex);
        if (!Singleton<T>::m_instance) {
            Singleton<T>::m_instance.reset(new T());
        }
    }
    return Singleton<T>::m_instance.get();
}

// 0x000cc92c ffsdk::Singleton<FanRunInfo>::instance (explicit
// instantiation is not a definition, so no ADDRESS anchor here -
// anchor lives in rebrew-functions.toml, cf. ff_batch8_singletons.cpp)
template FanRunInfo *Singleton<FanRunInfo>::instance();

} // namespace ffsdk
