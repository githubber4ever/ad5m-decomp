#include <stdint.h>
#include <unistd.h>
#include <fstream>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_rodata_anchor_trp() { return __func__; }

struct GXFileHeader {
    uint8_t pad00[0x18];
    int gcodeStart; // +0x18
    uint8_t pad1c[0x3c - 0x1c];
};

class SerialObject : public QObject {
public:
    QMutex m_recoveryMutex;         // +0x08
    QStringList m_list0c;           // +0x0c
    QStringList m_list10;           // +0x10
    bool m_b14;                     // +0x14
    bool m_b15;                     // +0x15
    bool m_b16;                     // +0x16

    void testReadPrint(QString fileName, bool flag);
};

// Draft for 0x000b9ad4 (_ZN12SerialObject13testReadPrintE7QStringb)
void SerialObject::testReadPrint(QString fileName, bool)
{
    QFileInfo fileInfo(fileName);
    std::ifstream ifs;
    m_b14 = false;
    std::string line;
    m_list0c.clear();
    m_b16 = false;
    m_b15 = false;
    if (fileInfo.suffix() == "gx") {
        ifs.open(fileName.toStdString(), std::ios::in | std::ios::binary);
        if (!ifs) {
            return;
        }
        GXFileHeader header;
        if (!ifs.read(reinterpret_cast<char *>(&header), sizeof(header))) {
            return;
        }
        ifs.close();
        ifs.open(fileName.toStdString().c_str(), std::ios::in);
        if (!ifs) {
            return;
        }
        ifs.seekg(static_cast<uint32_t>(header.gcodeStart), std::ios::beg);
    } else {
        ifs.open(fileName.toStdString(), std::ios::in | std::ios::binary);
    }
    while (std::getline(ifs, line)) {
        m_list0c.append(QString(line.c_str()).trimmed());
        if (m_list0c.size() == 400) {
            m_b14 = true;
            qDebug() << __func__ << " length = 400";
            while (!m_b16) {
                usleep(1000);
            }
            m_list0c.clear();
            m_b16 = false;
        }
    }
    m_b15 = true;
}
