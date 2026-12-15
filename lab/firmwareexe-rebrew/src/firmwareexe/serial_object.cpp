#ifndef QT_NO_EXCEPTIONS
#define QT_NO_EXCEPTIONS
#endif
#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>
#include <memory>

// Staged Qt 4.8.6 headers live in the untracked build/ tree; rebrew
// compiles with the per-function cflags recorded in
// rebrew-functions.toml (-I../../build/upstream-libs/qt-4.8.6/include).
// 32 bound functions carry no Qt cflags (project-default -O2) and must
// compile without the staged headers, so use __has_include (GCC 4.9
// supports it): real Qt when -I is present (loop-fan functions below
// need the inlined QString dtor/ctor), else 4B stubs matching the
// stock layout (.symtab: _ZN7QStringD1E/_ZN7QMutex4lockEv are
// out-of-line PLT calls in the stub-flag functions, e.g. setRecvId
// @0xb5818 calls QMutex::lock @0x31570 and unlock @0x319fc via blx,
// setzAdjustPrinting @0xb7c38 calls QString::operator= @0x31a1c).
// Do not "fix" this with relative includes into build/ (forbidden).
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#include <QtCore/QObject>
#include <QtCore/QMutex>
#include <QtCore/QTextStream>
#include <QtCore/QDebug>
#else
class QString {
public:
    // Real Qt 4.8.6 qstring.h:618 `Data *d` (4B); named Data is
    // that upstream type (layout-identical stand-in in stub rows).
    struct Data;
    Data *d;
    QString();
    ~QString();
    QString(const QString &other);
    QString &operator=(const QString &other);
    QString(const char *str);
};
class QMutex {
public:
    // Real Qt 4.8.6 qmutex.h:98 `QMutexData *d` (4B).
    struct QMutexData;
    QMutexData *d;
    QMutex();
    ~QMutex();
    void lock();
    void unlock();
};
class QTextStream;
class QDebug;
// 8B non-polymorphic stub base (vptr + d_ptr words): preserves the
// stock QObject-base layout in the no-Qt-flag rows without emitting
// a vtable (SerialObject declares no virtuals in this TU).
class QObject {
public:
    // Named words of the 8B head above (vptr + d_ptr, qobject.h:320
    // QScopedPointer<QObjectData> 4B wrapper): SerialObject touches
    // neither in this TU, so spelling them cannot change codegen.
    void *m_vptr; // +0x00
    void *d_ptr;  // +0x04
};
#endif

// Real Qt 4.8.6 headers (staged, -std=gnu++11 -ffunction-sections flags):
// QString/QMutex are 4B on ARM32, so offsets below are unchanged from the
// former stub view. The switch is required for the loop-fan functions:
// stock inlines QString::~QString (ldrex/sub.w/strex/teq + QString::free)
// and QString(const char*) via fromAscii_helper, which stub declarations
// (out-of-line dtor) cannot reproduce. All pre-existing functions were
// re-verified RELOC/EXACT under these flags after the switch.
// Canonical SerialObject layout (reconciled 2026-12-13):
// ff_batch11_serial_app.cpp (staged Qt, same offsets) and
// ff_batch11_qt_core.cpp supply the field names/types for pad regions
// split below. Every offset was verified against `rebrew binary asm show`
// of the owning function (see per-field VA comments).
// APIType itself is canonical in include/classes/SerialObject.h
// (included below under the Qt guard); spelled here only for the
// stub-flag rows.
#if !(defined(__has_include) && __has_include(<QtCore/QString>))
enum APIType {
    APIType_Default = 0
};
#endif

namespace ffsdk {
// Canonical per ffsdk.cpp: sole member is pthread_mutex_t (24B ARM32).
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
};
} // namespace ffsdk

// Canonical layout per ff_batch7_extra.cpp / ff_batch10_o0_sdk_o2.cpp:
// 12 bools +0x00..+0x0b, then ffsdk::Mutex at +12 (sizeof 36).
// chamberFan +0x02, light +0x04, tvocFanOn +0x0a evidenced; rest
// opaque (ctor/initFanInfo clear all but +0x04/+0x0a). Loop fans
// below set b5 (+0x05) only. No standalone FanInfo type exists in
// firmwareExe .symtab (no _ZTI5FanInfo/_ZTI7FanInfo): the symbol is
// _ZN10FanRunInfo10getFanInfoEv @0x184b71 and the definition TU
// (ff_batch7_controllers.cpp) returns FanRunInfo* (this). The
// former TU-local `struct FanInfo` + `FanInfo *getFanInfo()` here
// mangled the call to a phantom return type; spelling FanRunInfo*
// keeps the call target _ZN10FanRunInfo10getFanInfoEv.
class FanRunInfo {
public:
    bool b0;
    bool b1;
    bool chamberFan; // +0x02
    bool b3;
    bool light;      // +0x04
    bool b5;         // +0x05 (set by loop fans below)
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool tvocFanOn;  // +0x0a
    bool b11;
    ffsdk::Mutex m_mutex; // +12
    FanRunInfo();
    ~FanRunInfo();
    FanRunInfo *getFanInfo();
};

#if defined(__has_include) && __has_include(<QtCore/QString>)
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

// Stock inlines this into callers (unique_ptr::reset -> default_delete
// on replacement, cf. instance() @0xcc92c in ff_batch10_o0_sdk_o2.cpp).
template <>
inline FanRunInfo *Singleton<FanRunInfo>::instance()
{
    if (!Singleton<FanRunInfo>::m_instance) {
        MutexLocker locker(&Singleton<FanRunInfo>::m_mutex);
        if (!Singleton<FanRunInfo>::m_instance) {
            Singleton<FanRunInfo>::m_instance.reset(new FanRunInfo());
        }
    }
    return Singleton<FanRunInfo>::m_instance.get();
}
} // namespace ffsdk
#else
// No staged Qt headers and no -std=gnu++11 (project-default gnu++98):
// std::unique_ptr does not exist. Layout-identical stand-ins per
// firmwareExe .symtab (_ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE
// @0x6a189c OBJECT STB_GNU_UNIQUE(10) sec26 size 24 = pthread_mutex_t;
// ...10m_instanceE @0x6a18b4 OBJECT STB_GNU_UNIQUE(10) sec26 size 4
// = unique_ptr sole pointer):
// FanRunInfoPtr wraps the same single pointer; instance() keeps the
// stock double-checked idiom for the loop-fan-free stub functions.
namespace ffsdk {
struct FanRunInfoPtr {
    FanRunInfo *p;
    FanRunInfoPtr() : p(0) {}
    operator bool() const { return p != 0; }
    FanRunInfo *get() const { return p; }
    void reset(FanRunInfo *q) {
        if (p) {
            delete p;
        }
        p = q;
    }
};

template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static FanRunInfoPtr m_instance;
    static T *instance();
};

template <typename T>
Mutex Singleton<T>::m_mutex;

template <typename T>
FanRunInfoPtr Singleton<T>::m_instance;

template <>
inline FanRunInfo *Singleton<FanRunInfo>::instance()
{
    if (!Singleton<FanRunInfo>::m_instance) {
        MutexLocker locker(&Singleton<FanRunInfo>::m_mutex);
        if (!Singleton<FanRunInfo>::m_instance) {
            Singleton<FanRunInfo>::m_instance.reset(new FanRunInfo());
        }
    }
    return Singleton<FanRunInfo>::m_instance.get();
}
} // namespace ffsdk
#endif

class Config {
public:
    void setInternalFilter(bool status);
    void setExternalFilter(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class ClientAPI {
public:
    void clientClose();
    void clientOpen();
};

// Canonical class-owned header (include/classes/SerialObject.h):
// identical member offsets/names (m_recoveryMutex +0x08 etc.,
// sizeof 0x1e4) and VirtualSdcardInfo/APIType spellings; replaces
// the former local duplicate layout (same 0x1e4 size, verified by
// rebrew test). Stock _ZTI12SerialObject @0x3d820c base
// _ZTI7QObject @0x6a14d8; QObject base 8B (vptr+d_ptr) in both.
// Guarded: stub-flag rows (no Qt -I, gnu++98) have no real
// QString/QMutex/QObject, so the local layout below is kept for
// them (8B flat QObject head, m_recoveryMutex still +0x08).
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include "../../include/classes/SerialObject.h"
#else
// VirtualSdcardInfo as recovered in ff_batch7_extra.cpp
// (SerialObject::getVSInfoFilament) / ff_batch8_settings_ui.cpp
// (SerialObject::setVSInfoFilament): 20B at SerialObject+0x1b4.
// b0/b1 at +0x1b4/+0x1b5, name/string at +0x1b8, f8/float at +0x1bc,
// i12/int at +0x1c0, i16/int at +0x1c4, shared mutex at +0x1c8.
struct VirtualSdcardInfo {
    bool b0;                 // +0x00
    bool b1;                 // +0x01
    uint8_t pad[2];          // +0x02
    std::string name;        // +0x04 (4B pre-C++11 ABI)
    float f8;                // +0x08
    int i12;                 // +0x0c
    int i16;                 // +0x10
};

class SerialObject : public QObject {
public:
    // Stock _ZN12SerialObject5m_devE @0x6a19c0 (4B .bss sec26,
    // GLOBAL OBJECT): static QString (one rep pointer on ARM32
    // Qt4), per canonical ff_batch11_moreinfo.cpp. Declared-only
    // here (no body in this TU touches m_dev), so codegen-neutral.
    static QString m_dev;
    QMutex m_recoveryMutex;         // +0x08
    uint8_t pad0b[0x0d];
    bool m_canPoweroff;             // +0x19
    uint8_t pad1a[0x0e];            // +0x1a..0x27
    // ff_batch11_serial_app.cpp: setTemperatureStr (0xb5a10) locks +0x28;
    // temp getters (0xb5ab0..) lock +0x2c via QMutexLocker.
    QMutex m_temperatureMutex;      // +0x28 (0xb5a10 adds r4,r0,#0x28)
    QMutex m_mutex;                 // +0x2c (0xb5ab0 adds r5,r0,#0x2c)
    uint8_t pad1b2[0x04];           // +0x30..0x33
    QMutex m_e0Mutex;               // +0x34
    QMutex m_homedMutex;            // +0x38
    QMutex m_printingMutex;         // +0x3c
    QMutex m_filamentLenMutex;      // +0x40
    // ff_batch11_serial_app.cpp: setTemperatureStr stores QString at +0x44
    // (0xb5a52 add.w r0,r5,#0x44; blx QString::operator=).
    QString m_temperatureStr;       // +0x44
    uint8_t pad1c2[0x04];           // +0x48..0x4b
    int m_recoveryPrintSize;        // +0x4c
    uint8_t pad1c[0x04];
    float m_currentPrintFilamentLength; // +0x54
    uint8_t pad1d[0x08];
    pthread_t m_realPthread;        // +0x60
    int m_recvId;                   // +0x64
    QMutex m_recvIdMutex;           // +0x68
    ClientAPI *m_clientApi;         // +0x6c
    bool m_hostHappendError;        // +0x70
    bool m_stopBuild;               // +0x71
    bool m_buildPaused;             // +0x72 (pauseBuild/resumeBuild @0xc1xxx)
    uint8_t pad2[0x01];
    bool m_sendG28Status;           // +0x74
    bool m_saveConfig;              // +0x75
    bool m_connectFlashPrint;       // +0x76
    bool m_isPrinting;              // +0x77
    uint8_t pad3[0x01];
    bool m_e0Filament;              // +0x79
    bool m_rightFilamentDetect;     // +0x7a
    uint8_t pad3b[0x01];            // +0x7b
    // ff_batch11_serial_app.cpp fan setters: strb.w [r0,#0x7c/7d/7e/7f].
    bool m_coolLeftFanEnabled;      // +0x7c (0xb5598)
    bool m_coolRightFanEnabled;     // +0x7d (0xb5628)
    bool m_chamberFanEnabled;       // +0x7e (0xb5508)
    bool m_clearFanEnabled;         // +0x7f (0xb56b8)
    float m_coolRightFanValue;      // +0x80
    QMutex m_coolRightFanMutex;     // +0x84
    int m_realPrintSpeed;           // +0x88
    QMutex m_realPrintSpeedMutex;   // +0x8c
    uint8_t pad3c[0x24];            // +0x90..0xb3
    // PrintContinueConfig sub-fields (ff_batch11_serial_app.cpp): config
    // object at +0xb4 (loadPowerCfgFile 0xb7904 add.w r1,r4,#0xb4);
    // QString stores at +0xec (0xb55d8), +0xf0 (0xb5668), +0xf4, +0xf8
    // (0xb56d8). Stub-used m_speedPrinting/m_zAdjustPrinting sit inside
    // this span at +0xd0/+0xfc, so fields stay flat (no nested struct).
    // +0xf0/+0xf4 are m_rightCoolFan/m_chamberFan in ff_batch11_qt_core.cpp.
    // Canonical nested view (ff_batch11_serial_app.cpp PrintContinueConfig):
    // pad0 0x1c, m_speedPrinting cfg+0x1c, pad1 to cfg+0x38,
    // m_coolLeftFan cfg+0x38, m_coolRightFan cfg+0x3c, m_chamberFan
    // cfg+0x40, m_clearFan cfg+0x44, m_zAdjustPrinting cfg+0x48, pad2 to
    // cfg+0x68, m_str cfg+0x68 (= Serial+0x11c below). Flat fields here
    // are the same slots; do not nest (would change stub-TU codegen).
    uint8_t padPower0a[0x1c];       // +0xb4..0xcf (PrintContinueConfig pad0)
    int m_speedPrinting;            // +0xd0
    uint8_t padPower0b[0x18];       // +0xd4..0xeb
    QString m_powerCfgCoolLeftFan;  // +0xec (m_powerCfg.m_coolLeftFan)
    QString m_coolRightFan;         // +0xf0 (m_powerCfg.m_coolRightFan)
    QString m_chamberFan;           // +0xf4 (m_powerCfg.m_chamberFan)
    QString m_powerCfgClearFan;     // +0xf8 (m_powerCfg.m_clearFan)
    QString m_zAdjustPrinting;      // +0xfc
    uint8_t padPower1[0x1c];        // +0x100..0x11b
    QString m_powerCfgStr;          // +0x11c (m_powerCfg.m_str; 0xb790c)
    QMutex m_powerCfgMutex;         // +0x120 (0xb78c2 adds r5,r0,#0x120)
    QString m_powerStr;             // +0x124 (0xb7910 add.w r0,r4,#0x124)
    uint8_t pad4[0x18];             // +0x128..0x13f
    int m_printFileTemperature;     // +0x140
    uint8_t pad5a[0x30];            // +0x144..0x173
    // ff_batch11_qt_core.cpp async-adjust flags: strb.w [r0,#0x174]
    // (0xb6482), #0x177 (0xb652c); +0x176 is named pad2 there.
    bool m_flagSpeed;               // +0x174
    bool m_flagZ;                   // +0x175
    bool m_pad176;                  // +0x176
    bool m_flagRightCoolFan;        // +0x177
    bool m_flagChamberFan;          // +0x178
    uint8_t pad5b2[0x1f];           // +0x179..0x197
    // ff_batch11_serial_app.cpp temp getters under m_mutex (+0x2c):
    // ldr.w [r4,#0x198/19c/1a0/1a4/1a8/1ac].
    int m_nozzleRightRealTemp;      // +0x198 (0xb5ae8)
    int m_nozzleRightTargetTemp;    // +0x19c (0xb5b6c)
    int m_bedRealTemp;              // +0x1a0 (0xb5cf8)
    int m_bedTargetTemp;            // +0x1a4 (0xb5d7c)
    int m_weightValue;              // +0x1a8 (0xb5bf0)
    int m_tvocValue;                // +0x1ac (0xb5c74)
    bool m_homedStatus;             // +0x1b0
    uint8_t pad5b[0x03];
    VirtualSdcardInfo m_vsInfo;     // +0x1b4 (20B -> 0x1c8)
    QMutex m_vsMutex;               // +0x1c8
    uint8_t pad5c[0x14];            // +0x1cc..0x1df
    float m_layerHeight;            // +0x1e0 (setLayerHeight @0xc2048)

    void slot_bedMeshInfo(QString info);
    void setShutDown();
    void stopBuild();
    void sendG28Status(bool status);
    void closeRealPthread();
    void startRecvPthread();
    void doApiAsyncRecv();
    void setRecvId(int id);
    int getRecvId();
    void setRightFilamentDetect(bool enable);
    void setSaveConfig(bool enable);
    void setConnectFlashPrint(bool connected);
    bool getE0Filament();
    // Staged consolidation (see VA-order note at setE0Filament below):
    // setE0Filament @0xb5868 has no toml row.
    void setE0Filament(bool enable);
    void setIsPrinting(bool printing);
    bool isPrinting();
    void setCanPoweroff(bool enable);
    void setCurrentPrintFilamentLength(float len);
    float getCurrentPrintFilamentLength();
    bool getHomedStatus();
    void apiClientClose();
    void apiClientOpen();
    void hostHappendError();
    void pauseBuild();
    void resumeBuild();
    void setRecoveryPrintSize(int size);
    int getRecoveryPrintSize();
    void setCoolRightFanValue(float val);
    float getCoolRightFanValue();
    void setRealPrintSpeed(int speed);
    int getRealPrintSpeed();
    void printFileTemperature(int temp);
    void savePowerCfgFile();
    void setzAdjustPrinting(QString val);
    void setSpeedPrinting(int speed);
    void setRightNozzleTemp(int temp);
    void setNozzleHeat(int temp);
    // Consolidated from batch7/batch8 (same default -O2 flags as this TU;
    // see consolidation note below). Bodies for setVSInfoFilament /
    // getVSInfoFilament / setHomedStatus are defined below in VA order
    // (0xb6628, 0xb6670, 0xb66ec) without ADDRESS anchors (their TOML
    // rows still bind ff_batch8_settings_ui.cpp / ff_batch7_extra.cpp /
    // ff_batch7_app.cpp, and rebrew anchor binding refuses the same VA
    // in two files); anchored relocation needs a binding-owned
    // follow-up editing those batch files + rebrew-functions.toml.
    // Re-verified 2026-12-14 (rebrew 6.154.0): `source rehome
    // VA=serial_object.cpp:<method>` previews OK but rewrites the row
    // symbol to _<method> (EXTRACT_ERROR), and a SYMBOL anchor here
    // conflicts with the stored binding -- so the unanchored copies
    // stay until a rehome verb preserves the mangled symbol.
    // (Re-confirmed this run: dry-run JSON for 0xb6628/0xb6670/0xb66ec
    // still yields _setVSInfoFilament/_getVSInfoFilament/_setHomedStatus;
    // `source binding rebind` refuses this file as outside the target
    // discovery roots, so no new verb path is available yet.)
    void setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s);
    void getVSInfoFilament(VirtualSdcardInfo &out);
    void setHomedStatus(std::string status);

    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
    void openExternalLoopFan();
    void openInternalLoopFan();
    void closeLoopFan();
};
#endif // __has_include(<QtCore/QString>)

// Stock _ZN12SerialObject5m_devE @0x6a19c0 (4B .bss sec26, GLOBAL
// OBJECT): static QString initialized by
// _GLOBAL__sub_I__ZN12SerialObject5m_devE @0x36088 (memset 4B +
// QString::QString() + __cxa_atexit dtor). Declared in both
// branches above (canonical header in the Qt branch, local stub
// class otherwise) but defined in no TU; define it here so the
// spliced build owns the storage instead of relying on the stock
// .bss copy. No body in this TU references m_dev, so bound-row
// codegen is unchanged.
QString SerialObject::m_dev;

// ADDRESS: FIRMWAREEXE 0x000b5500
void SerialObject::slot_bedMeshInfo(QString)
{
}

// ADDRESS: FIRMWAREEXE 0x000b5504
void SerialObject::setShutDown()
{
}

// ADDRESS: FIRMWAREEXE 0x000b57dc
void SerialObject::stopBuild()
{
    m_stopBuild = true;
}

// ADDRESS: FIRMWAREEXE 0x000b57e4
void SerialObject::sendG28Status(bool status)
{
    m_sendG28Status = status;
}

// ADDRESS: FIRMWAREEXE 0x000b57ec
void SerialObject::closeRealPthread()
{
    if (m_realPthread != 0) {
        pthread_cancel(m_realPthread);
        pthread_join(m_realPthread, 0);
        m_realPthread = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x000b580c
void SerialObject::startRecvPthread()
{
}

// ADDRESS: FIRMWAREEXE 0x000b5814
void SerialObject::doApiAsyncRecv()
{
}

// ADDRESS: FIRMWAREEXE 0x000b5818
void SerialObject::setRecvId(int id)
{
    m_recvIdMutex.lock();
    m_recvId = id;
    m_recvIdMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b5834
int SerialObject::getRecvId()
{
    m_recvIdMutex.lock();
    int ret = m_recvId;
    m_recvIdMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b5850
void SerialObject::setRightFilamentDetect(bool enable)
{
    m_rightFilamentDetect = enable;
}

// ADDRESS: FIRMWAREEXE 0x000b5858
void SerialObject::setSaveConfig(bool enable)
{
    m_saveConfig = enable;
}

// ADDRESS: FIRMWAREEXE 0x000b5860
void SerialObject::setConnectFlashPrint(bool connected)
{
    m_connectFlashPrint = connected;
}

// ADDRESS: FIRMWAREEXE 0x000b59f4
bool SerialObject::getE0Filament()
{
    m_e0Mutex.lock();
    bool ret = m_e0Filament;
    m_e0Mutex.unlock();
    return ret;
}

// Staged consolidation 2026-12-15: setE0Filament @0xb5868 (394B
// stock per skeleton inventory, SerialObject.cpp TU) has no
// rebrew-functions.toml row, so no ADDRESS anchor (anchoring an
// unbound VA yields invalid size 0 / SKIP); body staged unanchored
// in VA order between getE0Filament @0xb59f4 and setIsPrinting
// @0xb65e8. Verified vs stock (`rebrew binary asm show 0xb5868`):
// add.w r5,r0,#0x34 (m_e0Mutex lock) then strb.w r6,[r7,#0x79]
// (m_e0Filament store) -- same mutex pair as getE0Filament above;
// the 394B tail is the stock log/extra epilogue, not reproduced by
// this minimal body (staged text only, do not anchor).
// Default project -O2 stub flags, like every bound row in this TU;
// the staged-Qt (-std=gnu++11 -ffunction-sections) fragments in
// ff_batch11_serial_app.cpp are NOT staged here (see note (b) below).
void SerialObject::setE0Filament(bool enable)
{
    m_e0Mutex.lock();
    m_e0Filament = enable;
    m_e0Mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b65e8
void SerialObject::setIsPrinting(bool printing)
{
    m_printingMutex.lock();
    m_isPrinting = printing;
    m_printingMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b6608
bool SerialObject::isPrinting()
{
    m_printingMutex.lock();
    bool ret = m_isPrinting;
    m_printingMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b6624
void SerialObject::setCanPoweroff(bool enable)
{
    m_canPoweroff = enable;
}

// 0x000b6628 setVSInfoFilament (anchored bound body in
// ff_batch8_settings_ui.cpp, same default -O2 flags; unanchored copy
// here until rehome lands -- see class note above).
void SerialObject::setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s)
{
    m_vsMutex.lock();
    m_vsInfo.b1 = b2;
    m_vsInfo.f8 = f1;
    m_vsInfo.i12 = i1;
    m_vsInfo.i16 = i2;
    m_vsInfo.b0 = b1;
    m_vsInfo.name = s;
    m_vsMutex.unlock();
}

// 0x000b6670 getVSInfoFilament (anchored bound body in
// ff_batch7_extra.cpp, same default -O2 flags; unanchored copy here
// until rehome lands -- see class note above).
void SerialObject::getVSInfoFilament(VirtualSdcardInfo &out)
{
    m_vsMutex.lock();
    out.b0 = m_vsInfo.b0;
    out.b1 = m_vsInfo.b1;
    out.name = m_vsInfo.name;
    out.f8 = m_vsInfo.f8;
    out.i12 = m_vsInfo.i12;
    out.i16 = m_vsInfo.i16;
    m_vsMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b66b4
void SerialObject::setCurrentPrintFilamentLength(float len)
{
    m_filamentLenMutex.lock();
    m_currentPrintFilamentLength = len;
    m_filamentLenMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b66d0
float SerialObject::getCurrentPrintFilamentLength()
{
    m_filamentLenMutex.lock();
    float ret = m_currentPrintFilamentLength;
    m_filamentLenMutex.unlock();
    return ret;
}

// 0x000b66ec setHomedStatus (anchored bound body in ff_batch7_app.cpp,
// same default -O2 flags; unanchored copy here until rehome lands).
// Consolidated into VA order (0xb66ec between getCurrentPrintFilament-
// Length 0xb66d0 and getHomedStatus 0xb672c; body/flags unchanged).
void SerialObject::setHomedStatus(std::string status)
{
    m_homedMutex.lock();
    if (status.compare("xyz") == 0)
        m_homedStatus = true;
    else
        m_homedStatus = false;
    m_homedMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b672c
bool SerialObject::getHomedStatus()
{
    m_homedMutex.lock();
    bool ret = m_homedStatus;
    m_homedMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b6748
void SerialObject::apiClientClose()
{
    m_clientApi->clientClose();
}

// ADDRESS: FIRMWAREEXE 0x000b6750
void SerialObject::apiClientOpen()
{
    m_clientApi->clientOpen();
}

// ADDRESS: FIRMWAREEXE 0x000b6758
void SerialObject::hostHappendError()
{
    m_hostHappendError = true;
}

// ADDRESS: FIRMWAREEXE 0x000b76ac
void SerialObject::setRecoveryPrintSize(int size)
{
    m_recoveryMutex.lock();
    m_recoveryPrintSize = size;
    m_recoveryMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b76c8
int SerialObject::getRecoveryPrintSize()
{
    m_recoveryMutex.lock();
    int ret = m_recoveryPrintSize;
    m_recoveryMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b7840
void SerialObject::setCoolRightFanValue(float val)
{
    m_coolRightFanMutex.lock();
    m_coolRightFanValue = val;
    m_coolRightFanMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b7860
float SerialObject::getCoolRightFanValue()
{
    m_coolRightFanMutex.lock();
    float ret = m_coolRightFanValue;
    m_coolRightFanMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b787c
void SerialObject::setRealPrintSpeed(int speed)
{
    m_realPrintSpeedMutex.lock();
    m_realPrintSpeed = speed;
    m_realPrintSpeedMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b789c
int SerialObject::getRealPrintSpeed()
{
    m_realPrintSpeedMutex.lock();
    int ret = m_realPrintSpeed;
    m_realPrintSpeedMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b78b8
void SerialObject::printFileTemperature(int temp)
{
    m_printFileTemperature = temp;
}

// ADDRESS: FIRMWAREEXE 0x000b7c38
void SerialObject::setzAdjustPrinting(QString val)
{
    m_zAdjustPrinting = val;
    savePowerCfgFile();
}

// ADDRESS: FIRMWAREEXE 0x000b7c4c
void SerialObject::setSpeedPrinting(int speed)
{
    m_speedPrinting = speed;
    savePowerCfgFile();
}

// ADDRESS: FIRMWAREEXE 0x000bbc28
// SYMBOL: _ZN12SerialObject19openExternalLoopFanEv
// NOTE (batch --all EXTRACT_ERROR): rebrew-functions.toml rows for
// 0xbbc28/0xbbdd4/0xbbf80 carry demangled-style symbol=
// "_SerialObject::openExternalLoopFan" etc., which no compiled .obj
// emits; `rebrew test <file>`/`test 0xVA` resolve via the SYMBOL
// anchor above (RELOC 426/426B), but `rebrew test --all` uses the
// toml symbol verbatim and reports EXTRACT_ERROR. Repair belongs to
// the toml-owning lane: set symbol= to the mangled SYMBOL names
// here via rebrew CLI (never hand-edit toml); do not rename these
// C++ definitions or add asm aliases (assembler rejects `::`).
void SerialObject::openExternalLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=165", true, APIType_Default, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1", true, APIType_Default, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, APIType_Default, false, false);
    getConfigFile()->configFile()->setInternalFilter(false);
    getConfigFile()->configFile()->setExternalFilter(true);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = true;
}

// ADDRESS: FIRMWAREEXE 0x000bbdd4
// SYMBOL: _ZN12SerialObject19openInternalLoopFanEv
// See toml-drift note on openExternalLoopFan above (same repair).
void SerialObject::openInternalLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115", true, APIType_Default, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, APIType_Default, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, APIType_Default, false, false);
    getConfigFile()->configFile()->setInternalFilter(true);
    getConfigFile()->configFile()->setExternalFilter(false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = true;
}

// ADDRESS: FIRMWAREEXE 0x000bbf80
// SYMBOL: _ZN12SerialObject12closeLoopFanEv
// See toml-drift note on openExternalLoopFan above (same repair).
void SerialObject::closeLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115", true, APIType_Default, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, APIType_Default, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0", true, APIType_Default, false, false);
    getConfigFile()->configFile()->setInternalFilter(false);
    getConfigFile()->configFile()->setExternalFilter(false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = false;
}

// ADDRESS: FIRMWAREEXE 0x000bda4c
void SerialObject::setNozzleHeat(int temp)
{
    setRightNozzleTemp(temp);
}

// Staged-destructor consolidation probed 2026-12-15 and reverted:
// declaring `virtual ~SerialObject()` in the stub-branch class makes
// the destructor the key function, so GCC emits a local vtable and
// every bound body gains a vptr store (stopBuild 8B->NEAR_MATCHING
// 7/8B, setzAdjustPrinting SIZE_MISMATCH). D1 @0xb8968 / D0
// @0xb8b60 (bound in ff_batch7_dtors.cpp) therefore stay out of this
// TU until a rebind can move the D0 row with a vtable-compatible
// spelling; do not re-add the declaration here.

// --- Consolidation provenance (SerialObject fragmented TUs) ---
// .symtab STT_FILE: single original SerialObject.cpp TU (contiguous
// 0xb5501..0xc9055) + moc_SerialObject.cpp at 0x268dbd (kept separate).
// Fragments outside this TU by VA contiguity, all -O2:
//  (a) default flags (project -O2, minimal stubs) -- consolidated here:
//      0xb6628 setVSInfoFilament      ff_batch8_settings_ui.cpp
//      0xb6670 getVSInfoFilament      ff_batch7_extra.cpp
//      0xb66ec setHomedStatus         ff_batch7_app.cpp
//      Layout unified above (m_vsInfo/m_vsMutex at +0x1b4/+0x1c8,
//      m_homedStatus at +0x1b0). Unanchored cleanup copies of
//      setVSInfoFilament/getVSInfoFilament/setHomedStatus now live in
//      this TU in VA order (0xb6628/0xb6670 between setCanPoweroff
//      0xb6624 and setCurrentPrintFilamentLength 0xb66b4; 0xb66ec
//      between getCurrentPrintFilamentLength 0xb66d0 and
//      getHomedStatus 0xb672c), bodies copied verbatim from their
//      bound batch TUs;
//      anchored bodies stay in batch files until their rows
//      are rehomed (rebrew source rehome) in a run scoped to edit
//      those files + rebrew-functions.toml. Duplicating ADDRESS bodies
//      here now would duplicate VAs / definitions and rebrew refuses
//      the anchor binding conflict.
//  (b) staged-Qt-header flags (-O2 -std=gnu++11 -ffunction-sections
//      -I.../qt-4.8.6/include...) -- NOT merged into this stub TU:
//      0xb5508..0xb5d44, 0xb78c0 loadPowerCfgFile, 0xbb3a0..0xbb940
//      ff_batch11_serial_app.cpp; 0xb6478..0xb6584 ff_batch11_qt_core.cpp.
//      QMutexLocker-atomic / QString-number codegen from real Qt headers
//      differs from stub codegen; merging would break EXACT/RELOC.
//  (c) moc signal bodies at 0x268dd1..: moc_serial_object.cpp etc --
//      generated meta-object TU, kept separate by design.

#if defined(__has_include) && __has_include(<QtCore/QString>)
// ADDRESS: FIRMWAREEXE 0x000c1d10
// SYMBOL: _ZN12SerialObject11resumeBuildEv
// Stock loads __FUNCTION__ via ldr [pc] literal pool (file string
// via movw/movt); TU-wide merged constants (triggered by the
// m_dev definition above) switch it to movw/movt .LANCHOR1 (+8B,
// STUB 155/412). Per-function no-merge-constants restores the
// stock split materialization, as for MQTTAsync_freeMessage.
__attribute__((optimize("no-merge-constants"))) void SerialObject::resumeBuild()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_buildPaused = false;
}

// pauseBuild @0xc1eac: no rebrew-functions.toml row. Body is
// byte-identical except the second qDebug string loads via
// movw/movt instead of a literal pool (GCC pools duplicate
// constants across functions in one TU), so anchoring it here
// would record STUB; keep unanchored until split into its own TU.
void SerialObject::pauseBuild()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_buildPaused = true;
}
#endif
