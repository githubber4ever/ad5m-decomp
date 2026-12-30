#include <cstdint>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

enum APIType {
    API_TYPE_0 = 0
};

class SerialObject : public QObject {
    uint8_t pad[0x74 - sizeof(QObject)];
    bool m_sendG28Status;

public:
    static const QMetaObject staticMetaObject;
    QString sendGcodeCmd(QString command, bool wait, APIType api, bool, bool);
    void showSerialError(QString message, QString code, bool);
    bool homeManager(bool homeX, bool homeY, bool homeZ);
    bool checkResponseError(QString response);
};

bool SerialObject::homeManager(bool homeX, bool homeY, bool homeZ)
{
    QString xResponse;
    QString yResponse;
    QString zResponse;
    m_sendG28Status = true;
    for (int attempt = 0; attempt < 5; ++attempt) {
        if (homeZ) {
            sendGcodeCmd("G28 Z", true, API_TYPE_0, false, false).swap(zResponse);
            if (zResponse.contains("!!")) {
                qDebug() << __func__ << "zStr: " << zResponse << " try: " << attempt;
                continue;
            }
        }
        if (homeX) {
            sendGcodeCmd("G28 X", true, API_TYPE_0, false, false).swap(xResponse);
            if (xResponse.contains("!!")) {
                qDebug() << __func__ << "xStr: " << xResponse << " try: " << attempt;
                continue;
            }
        }
        if (homeY) {
            sendGcodeCmd("G28 Y", true, API_TYPE_0, false, false).swap(yResponse);
            if (yResponse.contains("!!")) {
                qDebug() << __func__ << "yStr: " << yResponse << " try: " << attempt;
                continue;
            }
        }
        if (homeX || homeY || homeZ) {
            break;
        }
    }
    sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    m_sendG28Status = false;

    const auto failed = [](const QString &response) {
        return response.contains("triggered after retract")
            || response.contains("!! No trigger")
            || response.contains("timeout during");
    };
    if (failed(zResponse) && homeZ) {
        if (zResponse.contains("triggered after retract")) {
            showSerialError(
                QString::fromAscii("E0014: ").append(
                    staticMetaObject.tr("Endstop z still triggered after retract.", 0)), "E0014", true);
        } else if (zResponse.contains("!! No trigger")) {
            showSerialError(
                QString::fromAscii("E0014: ").append(
                    staticMetaObject.tr("No trigger on probe.\nplease check level sensor.", 0)), "E0014", true);
        } else if (zResponse.contains("timeout during")) {
            showSerialError("E0014: " + staticMetaObject.tr("Timeout during homing z.", 0), "E0014", true);
        } else {
            showSerialError("E0014: " + staticMetaObject.tr("Z-Axis go home error.", 0), "E0014", true);
        }
        return false;
    }

    // Stock selects the error category from the Z response for all axes.
    if (failed(yResponse) && homeY) {
        if (zResponse.contains("triggered after retract")) {
            showSerialError(
                QString::fromAscii("E0013: ").append(
                    staticMetaObject.tr("Endstop y still triggered after retract.", 0)), "E0013", true);
        } else if (zResponse.contains("!! No trigger")) {
            showSerialError(
                QString::fromAscii("E0013: ").append(
                    staticMetaObject.tr("No trigger on probe.\nplease check level sensor.", 0)), "E0013", true);
        } else if (zResponse.contains("timeout during")) {
            showSerialError("E0013: " + staticMetaObject.tr("Timeout during homing y.", 0), "E0013", true);
        } else {
            showSerialError("E0013: " + staticMetaObject.tr("Y-Axis go home error.", 0), "E0013", true);
        }
        return false;
    }

    if (failed(xResponse) && homeX) {
        if (zResponse.contains("triggered after retract")) {
            showSerialError(
                QString::fromAscii("E0012: ").append(
                    staticMetaObject.tr("Endstop x still triggered after retract.", 0)), "E0012", true);
        } else if (zResponse.contains("!! No trigger")) {
            showSerialError("E0012: " + staticMetaObject.tr("No trigger on probe.\nplease check level sensor.", 0), "E0012", true);
        } else if (zResponse.contains("timeout during")) {
            showSerialError("E0012: " + staticMetaObject.tr("Timeout during homing x.", 0), "E0012", true);
        } else {
            showSerialError("E0012: " + staticMetaObject.tr("X-Axis go home error.", 0), "E0012", true);
        }
        return false;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x000b6760
// SYMBOL: _ZN12SerialObject18checkResponseErrorE7QString
bool SerialObject::checkResponseError(QString response)
{
    if (response == "// Klipper state: Shutdown") {
        return false;
    }

    QString message("");
    if (response.contains("Lost communication with MCU 'eboard'", Qt::CaseInsensitive)) {
        message = "E0002: " + staticMetaObject.tr("Lost communication with MCU eboard", 0);
        showSerialError(message, "E0002", false);
    } else if (response.contains("Move queue overflow", Qt::CaseInsensitive)) {
        message = "E0017: " + staticMetaObject.tr("Move queue overflow", 0);
        showSerialError(message, "E0017", false);
    } else if (response.contains("reports error: GSTAT", Qt::CaseInsensitive)) {
        message = "E0003: " + staticMetaObject.tr("TMC reports error:GSTAT", 0);
        showSerialError(message, "E0003", false);
    } else if (response.contains("Unable to read tmc", Qt::CaseInsensitive)) {
        message = "E0004: " + staticMetaObject.tr("Unable to read tmc", 0);
        showSerialError(message, "E0004", false);
    } else if (response.contains("mcu 'eboard': Unable to connect", Qt::CaseInsensitive)) {
        message = "E0005: " + staticMetaObject.tr("mcu eboard: Unable to connect", 0);
        showSerialError(message, "E0005", false);
    } else if (response.contains("Extrude below minimum temp", Qt::CaseInsensitive)) {
        message = "E0006: " + staticMetaObject.tr("Nozzle temperature error.", 0);
        showSerialError(message, "E0006", false);
    } else if (response.contains("extruder not heating at expected rate", Qt::CaseInsensitive)) {
        message = "E0007: " + staticMetaObject.tr("Extruder not heating at expected.\nPlease check extruder.", 0);
        showSerialError(message, "E0007", false);
    } else if (response.contains("extruder1 not heating at expected rate", Qt::CaseInsensitive)) {
        message = "E0008: " + staticMetaObject.tr("Extruder not heating at expected.\nPlease check extruder.", 0);
        showSerialError(message, "E0008", false);
    } else if (response.contains("heater_bed not heating at expected rate", Qt::CaseInsensitive)) {
        message = "E0009: " + staticMetaObject.tr("Platform not heating at expected.\nPlease check platform.", 0);
        showSerialError(message, "E0009", false);
    } else if (response.contains("chamber_heater not heating at expected rate", Qt::CaseInsensitive)) {
        message = "E0010: " + staticMetaObject.tr("chamber not heating at expected.\nPlease check chamber.", 0);
        showSerialError(message, "E0010", false);
    } else if (response.contains("Timer too close", Qt::CaseInsensitive)) {
        message = "E0011: " + staticMetaObject.tr("Host error, please restart !", 0);
        showSerialError(message, "E0011", false);
    } else if (response.contains("Exception in priming_handler")) {
        message = "E0116: " + staticMetaObject.tr("Exception in priming_handler.\nPlease copy the logs!", 0);
        showSerialError(message, "E0116", false);
    } else if (response.contains("Exception in flush_handler", Qt::CaseInsensitive)) {
        message = "E0117: " + staticMetaObject.tr("Exception in flush_handler.\nPlease copy the logs!", 0);
        showSerialError(message, "E0117", false);
    } else if (response.contains("Internal error on command", Qt::CaseInsensitive)
               && !response.contains("G1") && !response.contains("M")) {
        message = "E0118: " + staticMetaObject.tr("Internal error on command.\nPlease copy the logs!", 0);
        showSerialError(message, "E0118", false);
    } else if (response.contains("Missed scheduling of next", Qt::CaseInsensitive)) {
        message = "E0119: " + staticMetaObject.tr("Timing error.\nPlease copy the logs!", 0);
        showSerialError(message, "E0119", false);
    } else if (response.contains("shutdown: ADC out of range", Qt::CaseInsensitive)) {
        if (response.contains("eboard", Qt::CaseInsensitive)) {
            message = "E0122: " + staticMetaObject.tr("Extruder temperature error !", 0);
            showSerialError(message, "E0122", false);
        } else {
            message = "E0123: " + staticMetaObject.tr("Platform temperature error !", 0);
            showSerialError(message, "E0123", false);
        }
    } else if (response.contains("RESTART") || response.contains("FIRMWARE_RESTART")) {
        message = "E0120: " + staticMetaObject.tr("Restarted.\nPlease copy the logs!", 0);
        showSerialError(message, "E0120", false);
    } else {
        return false;
    }
    return true;
}

// Keep first QString temporary dtor out-of-line in checkResponseError.
static void __attribute__((used)) _ctx_qstr_dtor(QString &a) { a.~QString(); }
