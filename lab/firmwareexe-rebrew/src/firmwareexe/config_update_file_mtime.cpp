#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string>

#include <QtCore/QChar>
#include <QtCore/QDebug>
#include <QtCore/QString>

// No rodata anchor so __FUNCTION__ emits movw/movt matching stock.

namespace ffsdk {
struct Mutex {
    char pad[24];
    void lock();
    void unlock();
};
}

class Config {
public:
    char pad_00[0x2d8];
    ffsdk::Mutex m_fileMutex; // +0x2d8

    std::string getFileModifyTime();
    void setFileModifyTime(const std::string &v);
    void updateFileModifyTime(const std::string &fileName);
};

// ADDRESS: FIRMWAREEXE 0x000f2750
// SYMBOL: _ZN6Config20updateFileModifyTimeERKSs
void Config::updateFileModifyTime(const std::string &fileName)
{
    m_fileMutex.lock();
    std::string oldTime = getFileModifyTime();
    std::string newTime = oldTime;
    std::string cmd;
    QString qFileName = QString().fromStdString(fileName);

    if (QString().fromStdString(oldTime).indexOf('.') < 0) {
        qDebug() << "../source/config/Config.cpp" << __FUNCTION__ << "not find [.]";
        newTime = "202001010101.01";
    } else {
        std::string prefix;
        std::string suffix;
        size_t dot = oldTime.find('.');
        prefix = oldTime.substr(0, dot);
        suffix = oldTime.substr(dot + 1, oldTime.size() - dot - 1);
        int num = QString().fromStdString(suffix).toInt();
        num++;
        newTime = prefix + std::string(".") + QString().number(num).toStdString();
    }

    if (qFileName.contains(" ")) {
        qFileName = qFileName.replace(" ", "\\ ");
        qDebug() << "../source/config/Config.cpp" << "include space file name: " << qFileName;
    }
    if (qFileName.contains("(")) {
        qFileName = qFileName.replace("(", "\\(");
        qDebug() << "../source/config/Config.cpp" << "include space file name: " << qFileName;
    }
    if (qFileName.contains(")")) {
        qFileName = qFileName.replace(")", "\\)");
        qDebug() << "../source/config/Config.cpp" << "include space file name: " << qFileName;
    }

    cmd = std::string("touch -a -m -c -d ") + newTime + std::string(" ") + qFileName.toStdString();
    qDebug() << "../source/config/Config.cpp" << __FUNCTION__ << "cmd:"
             << QString().fromStdString(cmd) << "\n";
    int ret = system(cmd.c_str());
    qCritical() << "../source/config/Config.cpp" << __FUNCTION__ << "system ret : " << ret;
    setFileModifyTime(newTime);
    sync();
    m_fileMutex.unlock();
}
