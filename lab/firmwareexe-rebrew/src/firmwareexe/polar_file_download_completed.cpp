#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <cstdio>
#include <string>
#include <unistd.h>

class PolarClient : public QObject {
public:
    uint8_t pad08[0x14 - sizeof(QObject)];
    std::string string_0x14; // +0x14

    void func_emit_cloudPrint(QString filePath);
    void file_download_completed(QString gcodeFile);
};

static const char *__attribute__((used)) s_rodata_anchor_pfdc() { return __func__; }

// Draft for 0x00160044 (_ZN11PolarClient23file_download_completedE7QString)
void PolarClient::file_download_completed(QString gcodeFile)
{
    qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 217 << "gcodeFile=" << gcodeFile;
    if (gcodeFile == QString("/data") + "/" + QString().fromStdString(string_0x14)) {
        QString filePath = QString("/data") + "/" + QString().fromStdString(string_0x14);
        QFileInfo fileInfo(filePath);
        if (fileInfo.suffix() != "gx") {
            std::rename(filePath.toStdString().c_str(), (filePath + ".g").toStdString().c_str());
            sync();
            filePath += ".g";
        }
        func_emit_cloudPrint(filePath);
        qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 231 << "func_emit_cloudPrint";
        string_0x14 = "";
    }
}
