// Tool.cpp reconstruction (STT_FILE Tool.cpp, 7 funcs, 1832B;
// consolidation/TU audit 2026-12-15, rebrew 6.154.0): original TU
// ../source/common/Tool.cpp (rebrew source units). Bound rows:
// ctor @0x15bb90 (flashforge_ui.cpp), open_max @0x15bce8
// (ff_batch8_app_helpers.cpp), vpclose @0x15be60
// (ff_batch9_free_funcs.cpp) -- 3/7 matched per tu-coverage.txt.
// The 4 bodies below (strToUtf_8/isDigitStr/vpopen/system) have
// no toml rows; explicit --va/--size/--symbol tests (real Qt
// -I, project -O2 -std=gnu++11) measure NEAR/SIZE/STUB (strToUtf
// 160/172B, isDigitStr 144B emitted vs 166B stock, vpopen STUB,
// system 1066B emitted vs 1030B stock), so they stay skeletons
// for firmwareexe-near-miss-and-exact; do not anchor/promote
// here and do not merge into flashforge_ui.cpp without a toml
// rehome (same C++-method rehome refusal as ff_batch9_moc11.cpp).
// Qt includes are __has_include-guarded (moc_* pattern): under
// bare project cflags (no Qt -I) the file then fails only on the
// Tool bodies' QString use, not on missing headers.
// Tool ctor @0x15bb90 bound in flashforge_ui.cpp (no members);
// Tool::strToUtf_8 @0x15bb94, Tool::isDigitStr @0x15bc40, open_max
// @0x15bce8 + vpopen @0x15bd2c + vpclose @0x15be60 (popen.c fragment;
// open_max/vpclose bound in ff_batch8_app_helpers.cpp/
// ff_batch9_free_funcs.cpp over statics _ZL7openmax/_ZL8childpid/
// _ZL5maxfd @0x6a210c/10/14), Tool::system @0x15beb8. All three Tool
// methods static (sret/arg-only in r0/r1, no this):
// strToUtf_8 memset(buf,0,1024); per QChar: '\\' -> byte from
// mid(i+2,2).toUShort(0,16) (i+=4 total) else unicode()<=0xff ?
// (char)unicode() : 0; return QString::fromAscii(buf,-1).
// isDigitStr: toLatin1(); empty -> true; every byte digit or '.'.
// vpopen: mode "r"/"w" else errno=EINVAL return 0; pipe+vfork;
// child closes/dup2s pipe end to stdout, closes inherited
// childpid fds, execl("/bin/sh","sh","-c",cmd,0)+_exit(127);
// parent fdopen(other end,mode), childpid[fileno]=pid (alloc via
// open_max()+calloc when childpid null). system(): result.clear(),
// vpopen(cmd,"r"), fgets(1024B) lines w/ trailing '\n' stripped
// pushed as std::string, vpclose, return count; vpopen null ->
// qCritical() file/func/line/"open: "/strerror, return -1.
// __has_include guard per ff_batch9_moc11.cpp/moc_guider_print_state.cpp:
// bare project cflags carry no Qt -I (unlike the -I tests above).
#if defined(__has_include) && __has_include(<QtCore/QChar>) && \
    __has_include(<QtCore/QDebug>) && __has_include(<QtCore/QString>) && \
    __has_include(<QtCore/QTextStream>)
#include <QtCore/QChar>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#endif
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <vector>
#include <string>

// Canonical layout: Tool has no data members (all three methods
// static; ctor _ZN4ToolC1Ev @0x15bb90 is bare `bx lr`, 2B).
// Declared explicitly so the empty-ctor evidence is not lost.
class Tool {
public:
    Tool();
    static QString strToUtf_8(const QString &str);
    static bool isDigitStr(QString str);
    static int system(const char *cmd, std::vector<std::string> &result);
};
inline Tool::Tool() {}

// ADDRESS: FIRMWAREEXE 0x0015bb94
// SYMBOL: _ZN4Tool10strToUtf_8ERK7QString
QString Tool::strToUtf_8(const QString &str)
{
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    int i = 0;
    int j = 0;
    while (i < str.length()) {
        if (str.at(i) == QChar('\\')) {
            QString part = str.mid(i + 2, 2);
            buf[j] = (char)part.toUShort(0, 16);
            ++j;
            i += 4;
        } else {
            uint u = str.at(i).unicode();
            buf[j] = (u <= 0xff) ? (char)u : 0;
            ++j;
            ++i;
        }
    }
    return QString(buf);
}

// ADDRESS: FIRMWAREEXE 0x0015bc40
// SYMBOL: _ZN4Tool10isDigitStrE7QString
bool Tool::isDigitStr(QString str)
{
    QByteArray latin = str.toLatin1();
    const char *p = latin.data();
    bool ok = true;
    while (*p) {
        char c = *p;
        ok = ((c >= '0' && c <= '9') || c == '.') ? true : false;
        if (!ok)
            break;
        ++p;
    }
    return ok;
}

// vpopen file-statics (LOCAL .bss, declaration order; same block
// bound open_max/vpclose TUs read via _ZL7openmax).
// Symbol-verified (_ZL7openmax @0x6a210c, _ZL8childpid @0x6a2110,
// _ZL5maxfd @0x6a2114; open_max @0x15bce8, vpclose @0x15be60 bound
// in ff_batch8_app_helpers.cpp/ff_batch9_free_funcs.cpp).
// vpclose declared before vpopen's sibling bodies that use it
// only via Tool::system below; keep declaration order stable.
struct VpopenStatics {
    long openmax_v;
    pid_t *childpid;
    int maxfd;
};
extern VpopenStatics vpopen_statics asm("_ZL7openmax");
long open_max();
int vpclose(FILE *fp);

// ADDRESS: FIRMWAREEXE 0x0015bd2c
// SYMBOL: _Z6vpopenPKcS0_
FILE *vpopen(const char *cmd, const char *mode)
{
    FILE *fp = 0;
    pid_t pid;
    if (!((mode[0] == 'r' || mode[0] == 'w') && mode[1] == '\0')) {
        errno = EINVAL;
        return 0;
    }
    if (vpopen_statics.childpid == 0) {
        vpopen_statics.maxfd = open_max();
        vpopen_statics.childpid = (pid_t *)calloc(vpopen_statics.maxfd, sizeof(pid_t));
        if (vpopen_statics.childpid == 0)
            return 0;
    }
    int fd[2];
    if (pipe(fd) != 0)
        return 0;
    pid = vfork();
    if (pid < 0)
        return 0;
    if (pid == 0)
        goto child;
    // parent
    if (mode[0] == 'r') {
        close(fd[1]);
        fp = fdopen(fd[0], mode);
    } else {
        close(fd[0]);
        fp = fdopen(fd[1], mode);
    }
    goto done;
child:
    // child (stock @0x15bd36..0x15be5e): mode 'r' -> close(fd[1])+
    // dup2(fd[0],0); else close(fd[0])+dup2(fd[1],1) (each dup2 guarded
    // fd!=target, single close of source after dup2), then close
    // inherited childpid fds, execl("/bin/sh","sh","-c",cmd,0), _exit(127).
    if (mode[0] == 'r') {
        close(fd[1]);
        if (fd[0] != 0) {
            dup2(fd[0], 0);
            close(fd[0]);
        }
    } else {
        close(fd[0]);
        if (fd[1] != 1) {
            dup2(fd[1], 1);
            close(fd[1]);
        }
    }
    for (int i = 0; i < vpopen_statics.maxfd; ++i) {
        if (vpopen_statics.childpid[i] > 0)
            close(i);
    }
    execl("/bin/sh", "sh", "-c", cmd, (char *)0);
    _exit(127);
done:
    if (fp == 0)
        return 0;
    vpopen_statics.childpid[fileno(fp)] = pid;
    return fp;
}

// ADDRESS: FIRMWAREEXE 0x0015beb8
// SYMBOL: _ZN4Tool6systemEPKcRSt6vectorISsSaISsEE
int Tool::system(const char *cmd, std::vector<std::string> &result)
{
    result.clear();
    FILE *fp = vpopen(cmd, "r");
    if (fp == 0) {
        qCritical() << "../source/common/Tool.cpp" << "system" << 158 << "open: " << strerror(errno);
        return -1;
    }
    char buf[1024];
    while (fgets(buf, sizeof(buf), fp) != 0) {
        int len = strlen(buf);
        if (buf[len - 1] == '\n')
            buf[len - 1] = '\0';
        result.push_back(std::string(buf));
    }
    vpclose(fp);
    return (int)result.size();
}
