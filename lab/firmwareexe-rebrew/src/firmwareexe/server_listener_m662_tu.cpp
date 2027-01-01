#include <cstdint>
#include <cstring>
#include <string>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QIODevice>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QPixmap>

static const QString ICON_PATH = ":/res/icon/";
static const char *__attribute__((used)) s_rodata_anchor_m662() { return __func__; }

namespace ffsdk {
class FileManager {
public:
    static bool exists(const std::string &path);
    static std::string fileName(const std::string &path);
    static bool remove(const std::string &path);
};
} // namespace ffsdk

extern QPixmap readFileGetPixmap(QString path, int w, int h, bool flag);

struct M662Header {
    uint32_t magic;
    uint32_t count;
};

static inline uint32_t bswap32_m662(uint32_t v) {
    return __builtin_bswap32(v);
}

class ServerListener : public QObject {
public:
    uint8_t pad08[0x60 - sizeof(QObject)];
    M662Header m_m662Hdr;

    int cmd_M662(const std::string &param, std::string &rsp);
};

// Draft for 0x00101114 (_ZN14ServerListener8cmd_M662ERKSsRSs)
int ServerListener::cmd_M662(const std::string &param, std::string &rsp)
{
    qDebug() << "../source/common/ServerListener.cpp" << __func__ << "args:" << QString().fromStdString(param);
    QString filePath = QString().fromStdString(param).trimmed();
    QString thumPath = "";
    QString ext = filePath.split("/").last().split('.').last().trimmed();
    QFile file(filePath);
    if (file.exists()) {
        rsp = "CMD M662 Received.\r\n";
        rsp += "ok\r\n";
        int dataSize = 0;
        if (ext == "gx") {
            file.open(QIODevice::ReadOnly);
            int headerLen = 60;
            uint8_t header[headerLen];
            if (file.read((char *)header, headerLen) > 59) {
                uint16_t ver = *(uint16_t *)(header + 50);
                if (ver < 800) {
                    uint32_t endOff = *(uint32_t *)(header + 24);
                    uint32_t startOff = *(uint32_t *)(header + 20);
                    if (endOff != startOff) {
                        file.seek(startOff);
                        dataSize = (int)(endOff - startOff);
                    } else {
                        startOff = *(uint32_t *)(header + 16);
                        file.seek(startOff);
                        dataSize = (int)(endOff - startOff);
                    }
                }
            }
        } else if (ext == "3mf") {
            QString name = QString().fromStdString(ffsdk::FileManager::fileName(filePath.toStdString()));
            if (QFileInfo(name).suffix() == "3mf") {
                QString tmp;
                tmp = QString("/data/3mf/thum") + "/" + QFileInfo(name).completeBaseName() + ".png";
                QFile tf(tmp);
                if (!tf.exists()) {
                    thumPath = ICON_PATH + "G_File.png";
                } else {
                    thumPath = tmp;
                }
            }
        } else if (ext == "gcode") {
            QPixmap pix = readFileGetPixmap(filePath, 116, 112, true);
            QString bmpPath = "/data/M662.bmp";
            if (ffsdk::FileManager::exists(bmpPath.toStdString())) {
                ffsdk::FileManager::remove(bmpPath.toStdString());
                sync();
            }
            pix.save(bmpPath);
            sync();
            thumPath = bmpPath;
        } else {
            thumPath = ICON_PATH + "G_File.png";
        }
        if (dataSize == 0) {
            file.close();
            file.setFileName(thumPath);
            dataSize = (int)file.size();
            file.open(QIODevice::ReadOnly);
            qDebug() << "M662 file no picture, get G_File.png bufferSize:" << dataSize;
        }
        char buf[dataSize];
        memset(buf, 0, dataSize);
        file.read(buf, dataSize);
        file.close();
        m_m662Hdr.magic = 0xa2a22a2a;
        m_m662Hdr.count = bswap32_m662((uint32_t)dataSize);
        rsp.append((const char *)&m_m662Hdr, 8);
        qDebug() << "ack header length: " << rsp.size();
        rsp.append(buf, dataSize);
    } else {
        rsp = "CMD M662 Received.\r\n";
        rsp += "File not exists\r\n";
        rsp += "ok\r\n";
    }
    qDebug() << "ack total length: " << rsp.size();
    return 0;
}
