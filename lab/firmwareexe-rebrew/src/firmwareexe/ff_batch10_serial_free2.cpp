#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <errno.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <execinfo.h>
#include <unwind.h>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>

// ============================================================
// Crash handling: writeCrashToFd (0x000cd1c4, 190B) + registerCrashHandlers (0x000cd328, 140B) — VA-contiguous, shared sigaction/backtrace helpers
// ============================================================

struct UnwindState {
    int fd;
    int depth;
};

// _ZL14unwindCallbackP15_Unwind_ContextPv (LOCAL, CrashBacktrace.cpp,
// defined in ff_batch9_free_funcs.cpp) — static linkage, not extern "C".
static _Unwind_Reason_Code unwindCallback(_Unwind_Context *context, void *arg);

static const char *signalName(int sig)
{
    switch (sig) {
    case SIGSEGV: return "SIGSEGV";
    case SIGABRT: return "SIGABRT";
    case SIGFPE:  return "SIGFPE";
    case SIGILL:  return "SIGILL";
    case SIGBUS:  return "SIGBUS";
    default:      return "UNKNOWN";
    }
}

// ADDRESS: FIRMWAREEXE 0x000cd1c4
// SYMBOL: _ZL14writeCrashToFdiiP9siginfo_tPPvi
static __attribute__((used)) void writeCrashToFd(int fd, int sig, siginfo_t *info, void **bt, int n)
{
    dprintf(fd, "\n<CRASH> Caught signal: %s (%d)\n", signalName(sig), sig);
    if ((sig == SIGSEGV || sig == SIGBUS) && info) {
        dprintf(fd, "    Fault address: %p\n", info->si_addr);
    }
    write(fd, "    Stack backtrace:\n", 21);
    if (n > 0) {
        backtrace_symbols_fd(bt, n, fd);
    } else {
        write(fd, "    [trying ARM unwind fallback]\n", 33);
        UnwindState st;
        st.fd = fd;
        st.depth = 0;
        _Unwind_Backtrace(unwindCallback, &st);
    }
    write(fd, "    [end of crash backtrace]\n\n", 30);
}

// ============================================================
// registerCrashHandlers (0x000cd328, 140B)
// ============================================================

// _ZL12crashHandleriP9siginfo_tPv (LOCAL FUNC, .text 0xcd285, 100B,
// CrashBacktrace.cpp; defined in ff_batch9_app_o2.cpp). Original
// registerCrashHandlers loads 0xcd285 via MOVW/MOVT. Invented extern
// "crashSignalHandler" has no symbol in firmwareExe .symtab.
static void crashHandler(int sig, siginfo_t *info, void *ctx);

// ADDRESS: FIRMWAREEXE 0x000cd328
// SYMBOL: registerCrashHandlers
extern "C" void registerCrashHandlers()
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = crashHandler;
    sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigemptyset(&sa.sa_mask);
    sigaddset(&sa.sa_mask, SIGSEGV);
    sigaddset(&sa.sa_mask, SIGABRT);
    sigaddset(&sa.sa_mask, SIGFPE);
    sigaddset(&sa.sa_mask, SIGILL);
    sigaddset(&sa.sa_mask, SIGBUS);

    int sigs[5] = { SIGSEGV, SIGABRT, SIGFPE, SIGILL, SIGBUS };
    for (int i = 0; i < 5; ++i) {
        if (sigaction(sigs[i], &sa, 0) < 0) {
            write(2, "registerCrashHandlers: sigaction failed\n", 40);
        }
    }
}

// ============================================================
// 4. WIFINAMESPACE::Wifi::exec_cmd_get_output (0x000d7200, 364B)
// ============================================================

enum QtMsgType {
    QtDebugMsg = 0,
    QtWarningMsg = 1,
    QtCriticalMsg = 2,
    QtFatalMsg = 3
};

class QDebug {
public:
    void *stream;
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *s);
    QDebug &operator<<(int i);
};

namespace WIFINAMESPACE {
class Wifi {
public:
    static int exec_cmd_get_output(const std::string &cmd, std::string &out);
};
}

// ADDRESS: FIRMWAREEXE 0x000d7200
// SYMBOL: _ZN13WIFINAMESPACE4Wifi19exec_cmd_get_outputERKSsRSs
int WIFINAMESPACE::Wifi::exec_cmd_get_output(const std::string &cmd, std::string &out)
{
    out.clear();
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        QDebug(QtDebugMsg) << __FUNCTION__ << 964 << "popen failed:" << strerror(errno);
        return -1;
    }
    char buf[256];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf) - 1, fp)) != 0) {
        buf[n] = '\0';
        out += buf;
    }
    int status = pclose(fp);
    if (status != 0) {
        QDebug(QtDebugMsg) << __FUNCTION__ << 977 << "command exit status:" << status;
        return -1;
    }
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) {
        out.pop_back();
    }
    return 0;
}

// ============================================================
// QrencodeApp::convertToGrayImage (0x001ac584, 476B) — aligned to 4 mod 8
// ============================================================

namespace Qt {
enum ImageConversionFlag {
    AutoColor = 0x00000000
};
}

template <typename Enum>
class QFlags {
    int i;
public:
    inline QFlags(Enum f) : i(f) {}
    inline QFlags(const QFlags &o) : i(o.i) {}
};

// Canonical per ff_batch9_qwidget_thunks.cpp QPaintDevice: int painters
// at +0x04 (vptr +0x00); QImage::d stays at +0x08.
class QPaintDevice {
public:
    virtual ~QPaintDevice();
    int painters; // +0x04
};

class QImage : public QPaintDevice {
public:
    enum Format {
        Format_Invalid = 0,
        Format_ARGB32 = 5
    };
    void *d;
    QImage();
    QImage(int width, int height, Format format);
    QImage(const QImage &other);
    ~QImage();
    bool isNull() const;
    Format format() const;
    QImage convertToFormat(Format f, QFlags<Qt::ImageConversionFlag> flags = Qt::AutoColor) const;
    int width() const;
    int height() const;
    int bytesPerLine() const;
    const unsigned char *constScanLine(int y) const;
    unsigned char *scanLine(int y);
};

static inline int qRound(float d)
{
    return d >= 0.0f ? int(d + 0.5f) : int(d - int(d - 1) + 0.5f) + int(d - 1);
}

class QrencodeApp {
public:
    QImage convertToGrayImage(const QImage &src);
};

// ADDRESS: FIRMWAREEXE 0x001ac584
// SYMBOL: _ZN11QrencodeApp18convertToGrayImageERK6QImage
QImage QrencodeApp::convertToGrayImage(const QImage &src)
{
    if (src.isNull()) {
        return QImage();
    }
    QImage img = (src.format() == QImage::Format_ARGB32)
                     ? src
                     : src.convertToFormat(QImage::Format_ARGB32);
    int w = img.width();
    int h = img.height();
    if (img.isNull() || w <= 0 || h <= 0 || img.bytesPerLine() < w * 4) {
        return QImage();
    }
    QImage gray(w, h, QImage::Format_ARGB32);
    if (gray.isNull()) {
        return QImage();
    }
    for (int y = 0; y < h; ++y) {
        const unsigned char *srcLine = img.constScanLine(y);
        unsigned char *dstLine = gray.scanLine(y);
        for (int x = 0; x < w; ++x) {
            int r = srcLine[x * 4 + 2];
            int g = srcLine[x * 4 + 1];
            int b = srcLine[x * 4 + 0];
            unsigned char a = srcLine[x * 4 + 3];
            int gval = qRound(float(0.299 * r + 0.587 * g + 0.114 * b));
            unsigned char v = static_cast<unsigned char>(gval * 0.6);
            dstLine[x * 4 + 2] = v;
            dstLine[x * 4 + 1] = v;
            dstLine[x * 4 + 0] = v;
            dstLine[x * 4 + 3] = a;
        }
    }
    return gray;
}

// ============================================================
// 2. base64Encode (0x001b0568, 528B)
// ============================================================

// _ZL13g_Base64Chars: LOCAL OBJECT @0x6a230c, .bss idx26, size 4
// (std::string rep ptr; initialized by _GLOBAL__sub_I_... to
// "ABC...+/" rodata literal @0x3c0264). base64Encode loads 0x6a230c
// via MOVW/MOVT paired with _S_empty_rep_storage @0x6a12a0. No symbol
// named base64_chars exists in firmwareExe .symtab; not const (global
// ctor writes it). Declaration only (defined in its own TU): defining
// it here lets GCC fold the empty string and diverges from original.
extern const std::string g_Base64Chars __asm__("_ZL13g_Base64Chars"); // const: selects const operator[] matching original codegen; object itself is ctor-initialized in .bss

// ADDRESS: FIRMWAREEXE 0x001b0568
// SYMBOL: _Z12base64EncodePKhjRSs
int base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret)
{
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];

    ret = "";
    while (in_len--) {
        char_array_3[i++] = *(bytes_to_encode++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (i = 0; i < 4; i++)
                ret += g_Base64Chars[char_array_4[i]];
            i = 0;
        }
    }

    if (i) {
        for (j = i; j < 3; j++)
            char_array_3[j] = '\0';

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;

        for (j = 0; j < i + 1; j++)
            ret += g_Base64Chars[char_array_4[j]];

        while (i++ < 3)
            ret += '=';
    }

    return 0;
}

// ============================================================
// 6. joinHeaders (0x001d56a4, 116B)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001d56a4
// SYMBOL: _ZL11joinHeadersRKSt6vectorISsSaISsEE
static __attribute__((used)) std::string joinHeaders(const std::vector<std::string> &headers)
{
    std::string result;
    for (size_t i = 0; i < headers.size(); ++i) {
        if (i > 0) {
            result += "; ";
        }
        result += headers[i];
    }
    return result;
}

// ============================================================
// 3. UrlSaveBase64::base64Encode (0x0020f478, 528B)
// ============================================================

namespace UrlSaveBase64 {
extern const std::string g_Base64Chars; // _ZN13UrlSaveBase6413g_Base64CharsE: GLOBAL OBJECT @0x6a2470, .bss idx26, size 4 (std::string rep ptr; "-_" variant rodata @0x3c894c; const selects const operator[] matching original codegen)
int base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret);
} // namespace UrlSaveBase64

// ADDRESS: FIRMWAREEXE 0x0020f478
// SYMBOL: _ZN13UrlSaveBase6412base64EncodeEPKhjRSs
int UrlSaveBase64::base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret)
{
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];

    ret = "";
    while (in_len--) {
        char_array_3[i++] = *(bytes_to_encode++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (i = 0; i < 4; i++)
                ret += UrlSaveBase64::g_Base64Chars[char_array_4[i]];
            i = 0;
        }
    }

    if (i) {
        for (j = i; j < 3; j++)
            char_array_3[j] = '\0';

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;

        for (j = 0; j < i + 1; j++)
            ret += UrlSaveBase64::g_Base64Chars[char_array_4[j]];

        while (i++ < 3)
            ret += '=';
    }

    return 0;
}

// ============================================================
// 5. IsPointOnLine (0x00243dd4, 252B) — aligned to 4 mod 8
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00243dd4
// SYMBOL: _Z13IsPointOnLinedddddd
bool IsPointOnLine(double px0, double py0, double px1, double py1, double px2, double py2)
{
    bool flag = false;
    double d1 = (px1 - px0) * (py2 - py0) - (px2 - px0) * (py1 - py0);
    if ((fabs(d1) < 1e-6) && ((px0 - px1) * (px0 - px2) <= 0) && ((py0 - py1) * (py0 - py2) <= 0)) {
        return true;
    }
    return flag;
}

// ============================================================
// AliLiveUrlGenerator: md5_hash, generateAuthKey, generateHLSAuthKey, generateHLSPlayUrl — VA-contiguous 0x00262308-0x00263820, single class TU in original
// ============================================================

extern "C" unsigned char *MD5(const unsigned char *d, size_t n, unsigned char *md);

class AliLiveUrlGenerator {
public:
    std::string m_pushDomain; // +0x00
    std::string m_playDomain; // +0x04
    std::string m_pushKey;    // +0x08
    std::string m_playKey;    // +0x0c

    static std::string md5_hash(const std::string &input);
    static std::string generateAuthKey(const std::string &appName, const std::string &streamName, long timestamp, const std::string &key);
    static std::string generateHLSAuthKey(const std::string &appName, const std::string &streamName, long timestamp, const std::string &key);
    std::string generateHLSPlayUrl(const std::string &appName, const std::string &streamName, unsigned int expireSeconds) const;
};

// ADDRESS: FIRMWAREEXE 0x00262308
// SYMBOL: _ZN19AliLiveUrlGenerator8md5_hashERKSs
std::string AliLiveUrlGenerator::md5_hash(const std::string &input)
{
    unsigned char digest[16];
    MD5(reinterpret_cast<const unsigned char *>(input.c_str()), input.length(), digest);
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (int i = 0; i < 16; ++i) {
        ss << std::setw(2) << static_cast<int>(digest[i]);
    }
    return ss.str();
}

// ADDRESS: FIRMWAREEXE 0x002626dc
// SYMBOL: _ZN19AliLiveUrlGenerator15generateAuthKeyERKSsS1_lS1_
std::string AliLiveUrlGenerator::generateAuthKey(const std::string &appName, const std::string &streamName, long timestamp, const std::string &key)
{
    std::string uri = "/" + appName + "/" + streamName;
    std::string ts = std::to_string(static_cast<unsigned long long>(timestamp));
    std::string s = uri + "-" + ts + "-0-0-" + key;
    return ts + "-0-0-" + md5_hash(s);
}

// ADDRESS: FIRMWAREEXE 0x002632b8
// SYMBOL: _ZN19AliLiveUrlGenerator18generateHLSAuthKeyERKSsS1_lS1_
std::string AliLiveUrlGenerator::generateHLSAuthKey(const std::string &appName, const std::string &streamName, long timestamp, const std::string &key)
{
    std::string uri = "/" + appName + "/" + streamName + ".m3u8";
    std::string ts = std::to_string(static_cast<unsigned long long>(timestamp));
    std::string s = uri + "-" + ts + "-0-0-" + key;
    return ts + "-0-0-" + md5_hash(s);
}

// ============================================================
// generateHLSPlayUrl (0x00263820, 892B)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00263820
// SYMBOL: _ZNK19AliLiveUrlGenerator18generateHLSPlayUrlERKSsS1_j
std::string AliLiveUrlGenerator::generateHLSPlayUrl(const std::string &appName, const std::string &streamName, unsigned int expireSeconds) const
{
    long timestamp = time(0) + expireSeconds;
    std::string authKey = generateHLSAuthKey(appName, streamName, timestamp, m_playKey);
    return "http://" + m_playDomain + "/" + appName + "/" + streamName + ".m3u8?auth_key=" + authKey;
}
