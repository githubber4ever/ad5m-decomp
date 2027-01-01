// Draft for 0x00217f28 (_ZN5Utils6systemERKSs)
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_usys() { return __func__; }

class Utils {
public:
    static int system(const std::string &cmd);
};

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
