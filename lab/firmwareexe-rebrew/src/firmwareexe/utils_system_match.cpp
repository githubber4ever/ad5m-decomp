#include <errno.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_sys_utils_1300_w39_rodata_anchor() { return __func__; }

// ============================================================================
// 2. ethInsertStatus() (0x000a36c8, 1378 B)
// ============================================================================
// COPY-ADDR: FIRMWAREEXE 0x000a36c8
// COPY-SYM: _Z15ethInsertStatusv
bool ethInsertStatus()
{
    std::string cmd = "cat /sys/class/net/eth0/carrier";
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        qWarning() << "../source/common/common.cpp" << __FUNCTION__ << "popen file error";
        return false;
    }

    char buf[100];
    memset(buf, 0, sizeof(buf));
    fread(buf, 1, sizeof(buf), fp);
    pclose(fp);

    QString str = QString(buf).trimmed();
    qDebug() << "../source/common/common.cpp" << __FUNCTION__ << "str: " << str;
    return str == "1";
}

// ============================================================================
// 4. Utils::system(std::string const&) (0x00217f28, 1454 B)
// ============================================================================
class Utils {
public:
    static int system(const std::string &cmd);
};

// ADDRESS: FIRMWAREEXE 0x00217f28
// SYMBOL: _ZN5Utils6systemERKSs
int Utils::system(const std::string &cmd)
{
    if (cmd.empty()) {
        return 0;
    }

    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        qCritical() << "system: popen error : " << QString(strerror(errno));
        return -1;
    }

    char buf[4096];
    while (fgets(buf, sizeof(buf), fp) != NULL) {
        qDebug() << "system: " << QString().fromStdString(std::string(buf));
    }

    int status = pclose(fp);
    if (status == -1) {
        qCritical() << "system: pclose error : " << QString(strerror(errno));
        return -1;
    }

    if (status != 0) {
        qCritical() << "system: cmd (%s) return status (%d), return value(%d): "
                    << QString().fromStdString(cmd) << status << WEXITSTATUS(status);
        return -1;
    }

    return 0;
}

// ============================================================================
