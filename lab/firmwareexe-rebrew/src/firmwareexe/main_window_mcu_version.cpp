#include <stddef.h>
#include <stdint.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QMainWindow>

static const char *__attribute__((used)) s_rodata_anchor_mv() { return __func__; }

namespace ffsdk {
struct FileInfo {
    int type;
    int field_04;
    int field_08;
    std::string path;
    std::string name;
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &out, const std::string &path,
                         bool a, bool b, bool c, const std::string &d,
                         const std::vector<std::string> &suffix);
};
} // namespace ffsdk

class MainWindow : public QMainWindow {
public:
    QString mcuVersion();
};

// Draft for 0x0004c7f8 (_ZN10MainWindow10mcuVersionEv)
QString MainWindow::mcuVersion() {
    qCritical() << "../source/mainWindow.cpp" << __func__;

    std::vector<std::string> suffix;
    suffix.push_back(".xz");

    QString ver("0.0.0");
    QString fileName;
    std::vector<ffsdk::FileInfo> files;

    if (ffsdk::FileManager::entryList(files, "/opt/PROGRAM/control",
                                      false, false, false, "",
                                      std::vector<std::string>()) == 0) {
        for (size_t i = 0; i < files.size(); ++i) {
            QString().fromStdString(ffsdk::FileManager::fileName(files[i].path)).swap(fileName);
            qDebug() << __func__ << "fileName:" << fileName;
            if (files[i].type == 2) {
                ver = fileName;
            }
        }
    } else {
        QString::fromAscii("0.0.0").swap(ver);
    }

    qCritical() << "../source/mainWindow.cpp" << __func__ << "end";
    return ver;
}
