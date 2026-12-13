#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>
#include <unwind.h>
#include <string>

// ============================================================
// Qt language resource init/cleanup + destructor class
// ============================================================

extern bool qRegisterResourceData(int version, const unsigned char *tree,
                                  const unsigned char *name, const unsigned char *data);
extern bool qUnregisterResourceData(int version, const unsigned char *tree,
                                    const unsigned char *name, const unsigned char *data);

extern const unsigned char qt_resource_data_lang[];
extern const unsigned char qt_resource_name_lang[];
extern const unsigned char qt_resource_struct_lang[];
const unsigned char qt_resource_data_lang[8192] = { 1 };
const unsigned char qt_resource_name_lang[4096] = { 4 };
const unsigned char qt_resource_struct_lang[4096] = { 5 };

// ADDRESS: FIRMWAREEXE 0x00272360
// SYMBOL: _Z23qInitResources_languagev
int qInitResources_language()
{
    qRegisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
    return 1;
}

// ADDRESS: FIRMWAREEXE 0x00272380
// SYMBOL: _Z26qCleanupResources_languagev
int qCleanupResources_language()
{
    qUnregisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
    return 1;
}

struct qCleanupResources_language__dest_class__ {
    ~qCleanupResources_language__dest_class__();
};

// ADDRESS: FIRMWAREEXE 0x002723a0
// SYMBOL: _ZN40qCleanupResources_language__dest_class__D1Ev
qCleanupResources_language__dest_class__::~qCleanupResources_language__dest_class__()
{
    qUnregisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
}

// ============================================================
// unwindCallback
// ============================================================

struct UnwindState {
    int fd;
    int depth;
};

// ADDRESS: FIRMWAREEXE 0x000cd2e8
// SYMBOL: _ZL14unwindCallbackP15_Unwind_ContextPv
static __attribute__((used)) _Unwind_Reason_Code unwindCallback(_Unwind_Context *context, void *arg)
{
    UnwindState *state = static_cast<UnwindState *>(arg);
    if (state->depth >= 64) {
        return _URC_END_OF_STACK;
    }
    uintptr_t ip = _Unwind_GetIP(context);
    dprintf(state->fd, "  #%02d: 0x%08x\n", state->depth, static_cast<unsigned int>(ip));
    state->depth++;
    return _URC_NO_REASON;
}

// ============================================================
// pthreadM105
// ============================================================

enum QtMsgType {
    QtDebugMsg = 0,
    QtWarningMsg = 1,
    QtCriticalMsg = 2
};

class QDebug {
public:
    void *stream;
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *s);
};

class SerialObject {
public:
    void hostHeartCheckTemperature();
};

// ADDRESS: FIRMWAREEXE 0x000bd690
// SYMBOL: _Z11pthreadM105Pv
void *pthreadM105(void *arg)
{
    SerialObject *obj = static_cast<SerialObject *>(arg);
    QDebug(QtCriticalMsg) << "pthreadM105" << __FUNCTION__;
    while (true) {
        obj->hostHeartCheckTemperature();
        sleep(1);
    }
}

// ============================================================
// vpclose
// ============================================================

struct VpopenState {
    int maxfd;
    pid_t *childpid;
};
extern VpopenState g_vpopen;

// ADDRESS: FIRMWAREEXE 0x0015be60
// SYMBOL: _Z7vpcloseP8_IO_FILE
int vpclose(FILE *fp)
{
    if (g_vpopen.childpid == 0)
        return -1;
    int fd = fileno(fp);
    pid_t pid = g_vpopen.childpid[fd];
    if (pid == 0)
        return -1;
    g_vpopen.childpid[fd] = 0;
    if (fclose(fp) == EOF)
        return -1;
    int stat;
    while (waitpid(pid, &stat, 0) < 0) {
        if (errno != EINTR)
            return -1;
    }
    return stat;
}
