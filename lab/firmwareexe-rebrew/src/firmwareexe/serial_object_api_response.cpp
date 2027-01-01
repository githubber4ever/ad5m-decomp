// Draft for 0x000bef98 (_ZN12SerialObject13doApiResponseE7QString)

#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_dar()
{
    return __func__;
}

enum APIType {
    API_TYPE_0 = 0,
    API_TYPE_3 = 3
};

class SerialObject : public QObject {
public:
    uint8_t pad08[0x17 - 0x08];
    bool m_b17;                     // +0x17
    bool m_b18;                     // +0x18
    uint8_t pad19[0x1c - 0x19];
    QString m_str1c;                // +0x1c
    uint8_t pad20[0x3c - 0x20];
    QMutex m_printingMutex;         // +0x3c
    uint8_t pad40[0x71 - 0x40];
    bool m_stopBuild;               // +0x71
    uint8_t pad72;
    bool m_b73;                     // +0x73
    bool m_sendG28Status;           // +0x74
    uint8_t pad75[0x77 - 0x75];
    bool m_isPrinting;              // +0x77
    uint8_t pad78[0x7b - 0x78];
    bool m_b7b;                     // +0x7b
    uint8_t pad7c[0x90 - 0x7c];
    float m_f90;                    // +0x90

    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void checkResponseError(QString response);
    void bedMeshInfo(QString info);
    void doApiResponse(QString response);
};

void SerialObject::doApiResponse(QString response)
{
    checkResponseError(response);
    QString line = response;
    if (line.contains("check_level_pin")) {
        if (line.contains("PRESSED")) {
            m_b7b = true;
        }
    } else if (line.contains("probe at") && line.contains("z=")) {
        bedMeshInfo(line);
    } else if (line.contains("Calculating the best", Qt::CaseInsensitive) &&
               line.contains("for x axis", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Calculating the best", Qt::CaseInsensitive) &&
               line.contains("for y axis", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Recommended", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Done printing file")) {
        m_b18 = true;
    }

    if (line.contains("B:") && line.contains("T0:") && line.contains("V:")) {
        bedMeshInfo(line);
        m_str1c = line;
    } else {
        m_str1c = "";
    }

    if (m_b17 && line.contains("action:paused")) {
        m_b17 = false;
    }
    if (m_stopBuild && line.contains("action:cancel")) {
        m_b73 = true;
    }

    m_printingMutex.lock();
    bool isPrinting = m_isPrinting;
    m_printingMutex.unlock();

    if (isPrinting && m_f90 >= 0.4) {
        if (line.contains("timeout during homing")) {
            qCritical() << "../source/serial/SerialObject.cpp" << __func__ << "timeout during homing";
            m_sendG28Status = true;
            sendGcodeCmd("G28", true, API_TYPE_0, false, false);
            sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_sendG28Status = false;
            m_b18 = true;
        } else if (line.contains("!! No trigger")) {
            m_b18 = true;
        }
    }
}
