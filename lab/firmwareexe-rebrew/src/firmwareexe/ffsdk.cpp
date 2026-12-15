#include <stdint.h>
#include <pthread.h>
#include <stdio.h>
#include <string>
#include <vector>

// ffsdk core (class-owned TU, -O0): CommServer/CommListener,
// FileManager, compareFileInfo, Mutex/MutexLocker, NetworkServer,
// NetworkSocket, ZipImpl, VA order 0x002723f0-0x0027c2b0. All decls
// hoisted to the first ffsdk block (consolidated 2026-12-15; formerly
// FileManager/Mutex/MutexLocker/NetworkServer/NetworkSocket/ZipImpl
// definitions interleaved between bodies across two namespace
// blocks split by compareFileInfo -- see its comment below for why
// that body break remains). Do not merge -O2 Qt TUs here. cmd_default @0x00272440 is anchor-bound from
// this file only (its toml row carries no file/symbol binding; the
// other 27 rows bind here), so `rebrew test` on this file is what
// verifies it (RELOC, -O0 -std=gnu++11).
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0): NetworkServer
// cluster here (@0x278f58..0x2793e4: ctor, dtors, setMaxConnection/
// maxConnection/start/stop/startup/crc32) is contiguous in .symtab
// (nm -S) and -O0; crc32 @0x2793e4 is RELOC here, NOT the zlib crc32.c
// TU (lib_batch8_zlib_minizip.c, C -O2) - distinct by flags/language.
// Not consolidated further here (same -O0 family, stay split):
// ffsdk rows in ff_batch8_ffsdk.cpp (27), ff_batch8_ffsdk2.cpp (15;
// incl. ffupserver CloudClient/NetworkManager/UpdateServerImpl rows,
// not only ffsdk:: -- toml file= count), ff_batch9_o0_sdk.cpp (14;
// incl. StatusDetail/ffupserver rows), ff_batch9_o0_sdk2.cpp (8;
// incl. NetworkManager::get, CloudClient::generateSnapshot),
// ff_batch10_o0_sdk.cpp (13), ff_batch8_o0_extra.cpp (12; incl.
// ffupserver rows) all carry `-O0 -std=gnu++11` while this TU's 27
// bound rows carry bare `-O0` (cmd_default's unbound row is
// `-O0 -std=gnu++11`), and ff_batch11_o0_socket.cpp (1 row,
// socketThread) adds `-O0 -std=gnu++11 -ffunction-sections`;
// merging also matches the qualified-`ffsdk::` definitions here
// only via the short-name rehome form for single-word methods
// (nested/ctor/dtor rows such as cmdReceived/Mutex/ZipImpl refuse
// even that, `:` in a qualified NAME parses as a path),
// plus flag unification and a rebrew rehome (writes
// rebrew-functions.toml, never hand-edit), and the other files are
// outside this lane's writable scope. ffsdk_file_handle.cpp (4, bare -O0)
// matches these flags exactly but is likewise out of scope; no
// definition is duplicated here. Stock TUs are per class here
// (STT_FILE FileManager.cpp in metadata/tu-coverage.txt), not one
// stock ffsdk.cpp holding all of the above.
// std::function is forward-declared, not <functional>-included:
// this TU's toolchain-None group has no sysroot include path for
// <functional> (compile error verified 2026-12-14), and every use
// here is a const-ref parameter forwarded to the static overload.
namespace std {
template <typename Sig>
class function;
}

namespace ffsdk {

struct DeviceEvent;
class Mutex;

// Canonical per ff_batch8_ffsdk.cpp/ff_batch9_o0_sdk.cpp/
// ff_batch11_print_wifi.cpp: type/size/mtime/name/user. Only mtime
// (+0x08, compareFileInfo ldr [r,#8] @0x274c70) is read in this TU;
// the full layout keeps sizeof(FileInfo) identical when this TU is
// later merged with the -O0 ffsdk TUs (old-ABI string = 4B slots).
// Hoisted here (with FileManager's other decls) so FileManager's
// entryList signatures see the complete type, not just a fwd decl.
enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10

    FileInfo();
    ~FileInfo();
};

bool compareFileInfo(const FileInfo &a, const FileInfo &b);

class CommServer {
public:
    // Canonical per ff_batch8_ffsdk.cpp/ff_batch9_o0_sdk2.cpp/
    // ff_batch10_o0_sdk.cpp/ff_batch11_o0_socket.cpp: ctor @0x2724f0
    // stores mode 0/+4, new Mutex/+8, listener 0/+0xc. MODE_CMD=0 /
    // MODE_DATA=1 are the attested enumerators (ff_batch10_o0_sdk.cpp
    // mode()==MODE_CMD, setMode(MODE_DATA)); MODE_NONE in older TUs
    // named the same 0 slot. This TU references neither enumerator.
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };

    class CommListener {
    public:
        // _ZN5ffsdk10CommServer12CommListener16MachineStatusMsgE
        // @0x6a07c0 and ...13MotionModeMsgE @0x6a07e0: OBJECT GLOBAL
        // .data sec25, 32B each = 8x const char* (READY/BUILDING/...
        // and READY/MOVING/... .rodata strings; .symtab-verified,
        // cf. include/classes/ffsdk_CommServer_CommListener.h).
        // Decl only here: definition owns the storage.
        static const char *MachineStatusMsg[8];
        static const char *MotionModeMsg[8];
        typedef char MachineStatusMsg_size_must_be_32B[(sizeof(MachineStatusMsg) == 32) ? 1 : -1];
        typedef char MotionModeMsg_size_must_be_32B[(sizeof(MotionModeMsg) == 32) ? 1 : -1];
        // _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8, .rodata, 32B:
        // [0, _ZTI@0x60ab18, D1=0, D0=0, cmdReceived,
        // __cxa_pure_virtual, deviceEvent, cmd_default].
        // cmdReceived calls vptr+0x14 (cmd_default slot);
        // no onCmdReceived/v4 symbols exist in .symtab.
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
        CommListener();
        // Ctor @0x2723c4 (str vptr,[r3]; 0@[r3,#4]/[r3,#8]) zeroes two
        // 4B slots after the vptr; names unattested (canonical
        // ff_batch9_o0_sdk.cpp CommListener, RELOC-verified there).
        // Declaration-only here: the ctor body is anchored in
        // ff_batch9_o0_sdk.cpp, not duplicated (see TU head note).
        void *m_a; // +0x04 (0-initialised in ctor)
        void *m_b; // +0x08 (0-initialised in ctor)
    };

    // +0x00 vptr. Stock _ZTVN5ffsdk10CommServerE @0x60aac0, .rodata,
    // 24B: [0, _ZTI@0x60aaf8, D1=0, D0=0, __cxa_pure_virtual,
    // __cxa_pure_virtual]; vptr slots 2/3 (entries 4/5) are pure
    // start/stop, overridden
    // in NetworkServer (_ZTVN5ffsdk13NetworkServerE @0x60b830).
    // Canonical per ff_batch8_ffsdk2.cpp/ff_batch11_o0_socket.cpp;
    // this TU emits no CommServer vtable, so declaring the virtuals
    // changes no anchored body (offsets below unchanged).
    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
    CommMode m_mode;          // +0x04
    Mutex *m_mutex;           // +0x08 (ffsdk::Mutex*, ctor @0x2724f0)
    CommListener *m_listener; // +0x0c

    int mode() const;
    void setListener(CommListener *listener);
    void notifyListener(const std::string &ip, int port,
                        const std::string &cmd, std::string &rsp);
};

// Consolidated 2026-12-15: all class declarations hoisted into this
// single ffsdk decl prelude (formerly interleaved between bodies).
// declarations only; every body below stays in global VA order, so
// codegen and anchors are unchanged. NetworkServer derives from
// CommServer (declared above); MutexLocker/NetworkSocket use
// complete Mutex. compareFileInfo body remains the sole definition
// outside namespace ffsdk (see namespace-break note at its body).
class FileManager {
public:
    // Canonical per ff_batch8_ffsdk.cpp / ff_batch9_o0_sdk.cpp:
    // m_fileName +0x00 (ctor @0x273c20), m_thread +0x04 (ctor
    // str 0 @0x273c14, dtor ldr [this+4] @0x273c4e). This TU's
    // bodies touch only m_fileName; the thread slot keeps
    // sizeof(FileManager) identical to the defining TUs.
    std::string m_fileName; // +0x00
    pthread_t m_thread;     // +0x04

    const std::string &fileName() const;
    void setFileName(const std::string &fileName);
    int type() const;
    bool exists() const;
    bool remove();
    bool rename(const std::string &newName);
    bool copy(const std::string &newName, const std::function<void(int, int)> &cb);
    bool entryList(std::vector<FileInfo> &list, bool a, bool b, bool c,
                   const std::string &filter, const std::vector<std::string> &filters);

    static int type(const std::string &fileName);
    static bool exists(const std::string &fileName);
    static bool remove(const std::string &fileName);
    static bool rename(const std::string &oldName, const std::string &newName);
    static bool copy(const std::string &oldName, const std::string &newName,
                     const std::function<void(int, int)> &cb);
    static bool entryList(std::vector<FileInfo> &list, const std::string &path,
                          bool a, bool b, bool c, const std::string &filter,
                          const std::vector<std::string> &filters);
};

class Mutex {
public:
    pthread_mutex_t m_mutex;

    Mutex();
    ~Mutex();
    void lock();
    bool tryLock();
    void unlock();
    void *threadMutex();
};

class MutexLocker {
public:
    // Canonical per ff_batch8_ffsdk.cpp MutexLocker (ctor @0x278ea0
    // init-list m_mutex(mutex), relock() locks it): sole member
    // Mutex* at +0x00. This TU evidences only mutex() @0x278f00
    // (ldr [this]); ctor/dtor/relock/unlock stay with defining TU.
    Mutex *m_mutex; // +0x00

    Mutex *mutex() const;
};

// _ZN5ffsdk13NetworkServer8crcTableE: OBJECT GLOBAL @0x6a2808, .bss
// (ndx 26), size 1024B = uint32_t[256] (uint32_t == unsigned int on
// ARM32, so the ff_batch9_o0_sdk2.cpp `unsigned int crcTable[256]`
// spelling mangles identically); NetworkServer ctor fills it and
// crc32 loads 0x6a2808 via MOVW/MOVT. No g_crc32_table symbol
// exists. Decl only here: definition (zero-init .bss, no atexit)
// lives with the ctor TU, cf. ff_batch9_o0_sdk2.cpp.
class NetworkServer : public CommServer {
public:
    static uint32_t crcTable[256];
    typedef char crcTable_size_must_be_1024B[(sizeof(crcTable) == 1024) ? 1 : -1];

    // CommServer base (+0x00..+0x0f: vptr/mode/mutex/listener)
    // plus NetworkServer head per ff_batch9_o0_sdk2.cpp ctor
    // @0x278f58: flag @+0x10 (strb [r3,#16]), timeout/bufSize
    // @+0x14 (str [r3,#20]; name conflicts across TUs, see
    // ff_batch9_o0_sdk2.cpp), ip @+0x18 (adds #24 -> string
    // assign), port @+0x1c (str [r3,#28]).
    // This TU's setMaxConnection/maxConnection touch only +0x20
    // (str [r3,#0x20] @0x27909c), the slot the canonical ctor
    // initialises as m_backlog(10); stock symbol names the
    // accessors maxConnection, so the member keeps the canonical
    // ctor name with the alias noted here.
    // Base is typed (was pad0[0x10]): sizeof(CommServer)==0x10
    // here (vptr/m_mode/m_mutex/m_listener, no vtable emitted),
    // so +0x10/+0x14/+0x18/+0x1c/+0x20 offsets are unchanged.
    // +0x14 is m_bufSize per ff_batch9_o0_sdk2.cpp (ctor arg stored
    // at 0x278f7c used as receive buffer size at 0x279660, never as
    // timeout; was misnamed m_timeout here, rename is offset-safe).
    // Canonical per ff_batch9_o0_sdk2.cpp/ff_batch8_ffsdk2.cpp/
    // ff_batch11_o0_socket.cpp: m_flag +0x10 with implicit
    // alignment pad to m_bufSize +0x14 (no explicit pad10);
    // m_fd/m_thread/m_conns follow m_backlog in defining TUs.
    // Spelled here too (identical offsets) so this TU's
    // NetworkServer layout matches the defining TUs; no body
    // anchored here touches +0x24..+0x2f, so codegen is unchanged.
    bool m_flag;     // +0x10 (+0x11..+0x13 implicit alignment gap)
    int m_bufSize;   // +0x14
    std::string m_ip; // +0x18
    unsigned int m_port; // +0x1c
    int m_backlog;   // +0x20 (setMaxConnection/maxConnection slot)
    int m_fd;        // +0x24 (canonical ff_batch9_o0_sdk2.cpp)
    pthread_t m_thread; // +0x28
    std::vector<pthread_t> m_conns; // +0x2c (3-word vector, old ABI)

    void setMaxConnection(int maxConn);
    int maxConnection();
    static uint32_t crc32(const char *data, int len);
};

class NetworkSocket {
public:
    // Canonical per ff_batch8_ffsdk.cpp/ff_batch10_o0_sdk.cpp:
    // ctor @0x27aab0 stores 1@+0x00, fd@+0x04, new Mutex@+0x08.
    // +0x01..+0x03 is m_valid's implicit alignment gap before
    // m_socketFd (no explicit pad0, as in ff_batch8_ffsdk.cpp).
    bool m_valid;      // +0x00
    int m_socketFd;    // +0x04
    Mutex *m_mutex;    // +0x08 (not accessed in this TU)

    int socketFd() const;
    bool isValid() const;
};

class ZipImpl {
public:
    // No data member attested in any TU (ctor here is empty;
    // ff_batch8_ffsdk.cpp ZipImpl likewise memberless, methods
    // only). Keep empty-class spelling, not a guessed field.
    ZipImpl();
};


// ADDRESS: FIRMWAREEXE 0x002723f0
// SYMBOL: _ZN5ffsdk10CommServer12CommListener11cmdReceivedERKSsiS3_RSsRb
void ffsdk::CommServer::CommListener::cmdReceived(const std::string &ip, int port,
                                           const std::string &cmd, std::string &rsp,
                                           bool &handled)
{
    handled = cmd_default(ip, port, cmd, rsp);
}

// ADDRESS: FIRMWAREEXE 0x0027242c
// SYMBOL: _ZN5ffsdk10CommServer12CommListener11deviceEventERKNS_11DeviceEventE
void ffsdk::CommServer::CommListener::deviceEvent(const DeviceEvent &event)
{
    (void)event;
}

// ADDRESS: FIRMWAREEXE 0x00272440
// SYMBOL: _ZN5ffsdk10CommServer12CommListener11cmd_defaultERKSsiS3_RSs
int ffsdk::CommServer::CommListener::cmd_default(const std::string &ip, int port,
                                          const std::string &cmd, std::string &rsp)
{
    char buf[1024];
    snprintf(buf, 1024, "CMD %s%i ", ip.c_str(), port);
    rsp = buf;
    if (!cmd.empty()) {
        rsp.append(cmd);
        rsp.append(" ");
    }
    rsp.append("Received.\r\n");
    rsp.append("ok\r\n");
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00272594
// SYMBOL: _ZNK5ffsdk10CommServer4modeEv
int ffsdk::CommServer::mode() const
{
    return static_cast<int>(m_mode);
}

// ADDRESS: FIRMWAREEXE 0x002725dc
// SYMBOL: _ZN5ffsdk10CommServer11setListenerEPNS0_12CommListenerE
void ffsdk::CommServer::setListener(CommListener *listener)
{
    m_listener = listener;
}

// ADDRESS: FIRMWAREEXE 0x002728e0
// SYMBOL: _ZN5ffsdk10CommServer14notifyListenerERKSsiS2_RSs
void ffsdk::CommServer::notifyListener(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp)
{
    if (m_listener) {
        bool handled = false;
        m_listener->cmdReceived(ip, port, cmd, rsp, handled);
    }
}

// ADDRESS: FIRMWAREEXE 0x00273c7c
// SYMBOL: _ZNK5ffsdk11FileManager8fileNameEv
const std::string &ffsdk::FileManager::fileName() const
{
    return m_fileName;
}

// ADDRESS: FIRMWAREEXE 0x00273c90
// SYMBOL: _ZN5ffsdk11FileManager11setFileNameERKSs
void ffsdk::FileManager::setFileName(const std::string &fileName)
{
    m_fileName = fileName;
}

// ADDRESS: FIRMWAREEXE 0x00273cac
// SYMBOL: _ZNK5ffsdk11FileManager4typeEv
int ffsdk::FileManager::type() const
{
    return type(m_fileName);
}

// ADDRESS: FIRMWAREEXE 0x00273cc8
// SYMBOL: _ZNK5ffsdk11FileManager6existsEv
bool ffsdk::FileManager::exists() const
{
    return exists(m_fileName);
}

// ADDRESS: FIRMWAREEXE 0x00273ce4
// SYMBOL: _ZN5ffsdk11FileManager6removeEv
bool ffsdk::FileManager::remove()
{
    return remove(m_fileName);
}

// ADDRESS: FIRMWAREEXE 0x00273d00
// SYMBOL: _ZN5ffsdk11FileManager6renameERKSs
bool ffsdk::FileManager::rename(const std::string &newName)
{
    return rename(m_fileName, newName);
}

// ADDRESS: FIRMWAREEXE 0x00273d20
// SYMBOL: _ZN5ffsdk11FileManager4copyERKSsRKSt8functionIFviiEE
bool ffsdk::FileManager::copy(const std::string &newName, const std::function<void(int, int)> &cb)
{
    return copy(m_fileName, newName, cb);
}

// ADDRESS: FIRMWAREEXE 0x00273e74
// SYMBOL: _ZN5ffsdk11FileManager9entryListERSt6vectorINS_8FileInfoESaIS2_EEbbbRKSsRKS1_ISsSaISsEE
bool ffsdk::FileManager::entryList(std::vector<FileInfo> &list, bool a, bool b, bool c,
                            const std::string &filter, const std::vector<std::string> &filters)
{
    return entryList(list, m_fileName, a, b, c, filter, filters);
}

} // namespace ffsdk

// Namespace break is load-bearing: this free-function definition must
// stay outside namespace ffsdk with explicit ffsdk:: qualification --
// inside, the qualified spelling is ill-formed, and the unqualified
// spelling makes rebrew's anchor parser skip the 0x00274c64 record
// ("anchor names another function", verified 2026-12-15). All decls
// (incl. FileInfo) are hoisted in the first block above; only this
// one definition sits between the decl prelude and the bodies block,
// bodies remain VA-ordered.
// ADDRESS: FIRMWAREEXE 0x00274c64
// SYMBOL: _ZN5ffsdk15compareFileInfoERKNS_8FileInfoES2_
bool ffsdk::compareFileInfo(const ffsdk::FileInfo &a, const FileInfo &b)
{
    return a.mtime > b.mtime;
}

namespace ffsdk {

// ADDRESS: FIRMWAREEXE 0x00278e00
// SYMBOL: _ZN5ffsdk5MutexC2Ev
ffsdk::Mutex::Mutex()
{
    pthread_mutex_init(&m_mutex, 0);
}

// ADDRESS: FIRMWAREEXE 0x00278e1c
// SYMBOL: _ZN5ffsdk5MutexD2Ev
ffsdk::Mutex::~Mutex()
{
    pthread_mutex_destroy(&m_mutex);
}

// ADDRESS: FIRMWAREEXE 0x00278e38
// SYMBOL: _ZN5ffsdk5Mutex4lockEv
void ffsdk::Mutex::lock()
{
    pthread_mutex_lock(&m_mutex);
}

// ADDRESS: FIRMWAREEXE 0x00278e50
// SYMBOL: _ZN5ffsdk5Mutex7tryLockEv
bool ffsdk::Mutex::tryLock()
{
    return pthread_mutex_trylock(&m_mutex) == 0;
}

// ADDRESS: FIRMWAREEXE 0x00278e74
// SYMBOL: _ZN5ffsdk5Mutex6unlockEv
void ffsdk::Mutex::unlock()
{
    pthread_mutex_unlock(&m_mutex);
}

// ADDRESS: FIRMWAREEXE 0x00278e8c
// SYMBOL: _ZN5ffsdk5Mutex11threadMutexEv
void *ffsdk::Mutex::threadMutex()
{
    return &m_mutex;
}

// ADDRESS: FIRMWAREEXE 0x00278f00
// SYMBOL: _ZNK5ffsdk11MutexLocker5mutexEv
Mutex *ffsdk::MutexLocker::mutex() const
{
    return m_mutex;
}

// ADDRESS: FIRMWAREEXE 0x00279094
// SYMBOL: _ZN5ffsdk13NetworkServer16setMaxConnectionEi
void ffsdk::NetworkServer::setMaxConnection(int maxConn)
{
    m_backlog = maxConn;
}

// ADDRESS: FIRMWAREEXE 0x002790ac
// SYMBOL: _ZN5ffsdk13NetworkServer13maxConnectionEv
int ffsdk::NetworkServer::maxConnection()
{
    return m_backlog;
}

// ADDRESS: FIRMWAREEXE 0x002793e4
// SYMBOL: _ZN5ffsdk13NetworkServer5crc32EPKci
uint32_t ffsdk::NetworkServer::crc32(const char *data, int len)
{
    uint32_t crc = 0xffffffffu;
    for (int i = 0; i < len; ++i) {
        crc = (crc >> 8) ^ crcTable[(crc & 0xff) ^ (unsigned char)data[i]];
    }
    crc = ~crc;
    return crc;
}

// ADDRESS: FIRMWAREEXE 0x0027ab20
// SYMBOL: _ZNK5ffsdk13NetworkSocket8socketFdEv
int ffsdk::NetworkSocket::socketFd() const
{
    return m_socketFd;
}

// ADDRESS: FIRMWAREEXE 0x0027ab38
// SYMBOL: _ZNK5ffsdk13NetworkSocket7isValidEv
bool ffsdk::NetworkSocket::isValid() const
{
    return m_valid;
}

// ADDRESS: FIRMWAREEXE 0x0027c2b0
// SYMBOL: _ZN5ffsdk7ZipImplC1Ev
ffsdk::ZipImpl::ZipImpl()
{
}

} // namespace ffsdk
