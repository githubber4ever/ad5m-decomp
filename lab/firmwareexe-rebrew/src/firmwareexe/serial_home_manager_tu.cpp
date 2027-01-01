#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_hm() { return __func__; }

enum APIType { DefaultApi = 0 };

class SerialObject : public QObject {
    Q_OBJECT

public:
    bool homeManager(bool x, bool y, bool z);
    QString sendGcodeCmd(QString command, bool wait, APIType type, bool check, bool trace);
    void showSerialError(QString msg, QString code, bool show);

    uint8_t pad08[0x74 - sizeof(QObject)];
    bool m_isHoming; // +0x74
};

static_assert(__builtin_offsetof(SerialObject, m_isHoming) == 0x74, "m_isHoming offset");

// Draft for 0x000bc12c (_ZN12SerialObject11homeManagerEbbb)
bool SerialObject::homeManager(bool x, bool y, bool z)
{
    QString xStr;
    QString yStr;
    QString zStr;
    m_isHoming = true;
    for (int i = 0; i < 5; ++i) {
        bool ok = false;
        if (z) {
            zStr = sendGcodeCmd("G28 Z", true, DefaultApi, false, false);
            if (zStr.indexOf("!!") == -1) {
                ok = true;
            } else {
                qDebug() << __FUNCTION__ << "zStr: " << zStr << " try: " << i;
            }
        }
        if (x) {
            xStr = sendGcodeCmd("G28 X", true, DefaultApi, false, false);
            if (xStr.indexOf("!!") != -1) {
                qDebug() << __FUNCTION__ << "xStr: " << xStr << " try: " << i;
            }
        }
        if (y) {
            yStr = sendGcodeCmd("G28 Y", true, DefaultApi, false, false);
            if (yStr.indexOf("!!") != -1) {
                qDebug() << __FUNCTION__ << "yStr: " << yStr << " try: " << i;
            }
        }
        if (ok) {
            break;
        }
    }
    sendGcodeCmd("M400", true, DefaultApi, false, false);
    m_isHoming = false;

    if (zStr.indexOf("triggered after retract") == -1
        && zStr.indexOf("!! No trigger") == -1
        && zStr.indexOf("timeout during") == -1) {
        z = false;
    }
    if (z) {
        if (zStr.indexOf("triggered after retract") != -1) {
            showSerialError("E0014: " + tr("Endstop z still triggered after retract."), "E0014", true);
        } else if (zStr.indexOf("!! No trigger") != -1) {
            showSerialError("E0014: " + tr("No trigger on probe.\nplease check level sensor."), "E0014", true);
        } else if (zStr.indexOf("timeout during") != -1) {
            showSerialError("E0014: " + tr("Timeout during homing z."), "E0014", true);
        } else {
            showSerialError("E0014: " + tr("Z-Axis go home error."), "E0014", true);
        }
        return false;
    }
    if (yStr.indexOf("triggered after retract") == -1
        && yStr.indexOf("!! No trigger") == -1
        && yStr.indexOf("timeout during") == -1) {
        y = false;
    }
    if (y) {
        if (yStr.indexOf("triggered after retract") != -1) {
            showSerialError("E0013: " + tr("Endstop y still triggered after retract."), "E0013", true);
        } else if (yStr.indexOf("!! No trigger") != -1) {
            showSerialError("E0013: " + tr("No trigger on probe.\nplease check level sensor."), "E0013", true);
        } else if (yStr.indexOf("timeout during") != -1) {
            showSerialError("E0013: " + tr("Timeout during homing y."), "E0013", true);
        } else {
            showSerialError("E0013: " + tr("Y-Axis go home error."), "E0013", true);
        }
        return false;
    }
    if (xStr.indexOf("triggered after retract") == -1
        && xStr.indexOf("!! No trigger") == -1
        && xStr.indexOf("timeout during") == -1) {
        x = false;
    }
    if (x) {
        if (xStr.indexOf("triggered after retract") != -1) {
            showSerialError("E0012: " + tr("Endstop x still triggered after retract."), "E0012", true);
        } else if (xStr.indexOf("!! No trigger") != -1) {
            showSerialError("E0012: " + tr("No trigger on probe.\nplease check level sensor."), "E0012", true);
        } else if (xStr.indexOf("timeout during") != -1) {
            showSerialError("E0012: " + tr("Timeout during homing x."), "E0012", true);
        } else {
            showSerialError("E0012: " + tr("X-Axis go home error."), "E0012", true);
        }
        return false;
    }
    return true;
}
