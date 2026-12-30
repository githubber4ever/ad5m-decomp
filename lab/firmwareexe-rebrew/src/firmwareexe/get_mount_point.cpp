#include <QtCore/QStringList>
#include <QtCore/QRegExp>
#include <fstream>
#include <cerrno>
#include <unistd.h>

// ADDRESS: FIRMWAREEXE 0x000cd570
// SYMBOL: _Z13getMountPointRK7QStringRS_
bool getMountPoint(const QString &dev, QString &mountPoint) {
    if (access("/proc/mounts", R_OK) != 0) {
        return true;
    }
    std::ifstream ifs;
    std::string line;
    ifs.open("/proc/mounts");
    if (!ifs) {
        return errno != 0;
    }
    while (std::getline(ifs, line)) {
        const QString entry(line.c_str());
        const QStringList parts = entry.split(QRegExp("\\s+"), QString::SkipEmptyParts);
        if (parts.size() <= 2) {
            continue;
        }
        if (parts.at(0) == ("/dev/" + dev)) {
            mountPoint = parts.at(1);
            return true;
        }
    }
    ifs.close();
    return false;
}
