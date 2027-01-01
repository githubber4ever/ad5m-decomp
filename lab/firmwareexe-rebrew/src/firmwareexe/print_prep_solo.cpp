// Draft for 0x0013f76c (_ZN5Print13doPreparationEv)

#include <cstdlib>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>

enum APIType { API_TYPE_0 = 0 };

class SerialObject {
public:
    QString sendGcodeCmd(QString command, bool wait, APIType type, bool, bool);
    void homeManager(bool x, bool y, bool z);
    bool getHomedStatus();
    bool waitArriveTemperature(bool, bool, bool);
    bool checkLevelPinStatus();
    QString cmdProbeCalibration();
    QString cmdBedCalibration();
    void setPlatformHeat(int temperature);
    void setRightNozzleTemp(int temperature);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    bool getHomeCompleted();
};

class Print : public QDialog {
public:
    char pad14[0x18 - sizeof(QDialog)];
    bool m_probeDone;
    bool m_probeActive;
    char pad1a[2];
    float m_probeZ;
    bool m_preparationFailed;
    char pad21[3];
    QString m_preparationError;
    char pad28[0x60 - 0x28];
    SerialObject *m_serial;
    char pad64[0x9a - 0x64];
    bool m_recovery;
    bool m_levelRecovery;
    bool m_levelComplete;
    bool m_localPrint;
    char pad9e[0xab - 0x9e];
    bool m_cancelPreparation;
    char padac[0xe8 - 0xac];
    int m_nozzleTarget;
    char padec[4];
    int m_bedTarget;
    char padf4[0x180 - 0xf4];
    float m_mesh[25][3];
    char pad2ac[0x3cc - 0x2ac];
    int m_meshRow;
    int m_meshColumn;

    static const QMetaObject staticMetaObject;
    static QString tr(const char *text) { return staticMetaObject.tr(text, nullptr); }
    void doPreparation();
    void checkZ();
    void saveLevelPrintData();
};

static_assert(__builtin_offsetof(Print, m_probeDone) == 0x18, "m_probeDone offset");
static_assert(__builtin_offsetof(Print, m_probeZ) == 0x1c, "m_probeZ offset");
static_assert(__builtin_offsetof(Print, m_preparationError) == 0x24, "m_preparationError offset");
static_assert(__builtin_offsetof(Print, m_serial) == 0x60, "m_serial offset");
static_assert(__builtin_offsetof(Print, m_recovery) == 0x9a, "m_recovery offset");
static_assert(__builtin_offsetof(Print, m_cancelPreparation) == 0xab, "m_cancelPreparation offset");
static_assert(__builtin_offsetof(Print, m_nozzleTarget) == 0xe8, "m_nozzleTarget offset");
static_assert(__builtin_offsetof(Print, m_bedTarget) == 0xf0, "m_bedTarget offset");
static_assert(__builtin_offsetof(Print, m_mesh) == 0x180, "m_mesh offset");
static_assert(__builtin_offsetof(Print, m_meshRow) == 0x3cc, "m_meshRow offset");
static_assert(__builtin_offsetof(Print, m_meshColumn) == 0x3d0, "m_meshColumn offset");

void Print::doPreparation()
{
    QString response;
    m_preparationError = "";
    m_preparationFailed = false;
    m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    int homeAttempt = 0;
    while (homeAttempt < 5) {
        m_serial->homeManager(true, true, true);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        sleep(2);
        if (MainWindow::instMainWindow->getHomeCompleted())
            break;
        ++homeAttempt;
    }
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    if (!m_cancelPreparation) {
        m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=1800", true, API_TYPE_0, false, false);
        if (m_recovery) {
            if (m_levelRecovery) {
                m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=default", true, API_TYPE_0, false, false);
                m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            } else {
                m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=MESH_DATA", true, API_TYPE_0, false, false);
                m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            }
            return;
        }
        if (!m_localPrint) {
            checkZ();
            m_serial->sendGcodeCmd("G1 X110 Y110 F6000", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=MESH_DATA", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("G1 Z50 F3000", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_levelComplete = false;
            if (m_cancelPreparation) {
                goto preparationFailed;
            }
            return;
        }

        goto prepareLocalPrint;
    }

preparationFailed:
    m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
    m_serial->setPlatformHeat(0);
    m_serial->setRightNozzleTemp(0);
    m_serial->sendGcodeCmd("M106 S0 T0", true, API_TYPE_0, false, false);
    m_preparationFailed = true;
    return;

prepareLocalPrint:
    sleep(2);
    if (!m_serial->getHomedStatus()) {
        m_serial->homeManager(true, true, true);
    }
    m_probeDone = false;
    m_probeActive = true;
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    if (m_cancelPreparation) {
        goto preparationFailed;
    }
    m_serial->setPlatformHeat(qMax(m_bedTarget, 60));
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, false, true)) {
        sleep(1);
        if (m_cancelPreparation) {
            goto preparationFailed;
        }
    }
    m_serial->setRightNozzleTemp(m_nozzleTarget);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
        if (m_cancelPreparation) {
            goto preparationFailed;
        }
    }
    if (!m_serial->checkLevelPinStatus()) {
        m_preparationError = tr("Level probe can not clear.\nPlease check the level probe.");
        goto preparationFailed;
    }
    sleep(1);
    response = m_serial->cmdProbeCalibration();
    if (response.contains("No trigger")) {
        m_preparationError = tr("No trigger on probe.\nplease check level sensor.");
        goto preparationFailed;
    }
    if (response.contains("Probe triggered prior to movement")) {
        m_preparationError = tr("Probe triggered prior to movement.\nplease check level sensor.");
        goto preparationFailed;
    }
    if (response.contains("Endstop x still triggered")) {
        m_preparationError = tr("Endstop x still triggered after retract.");
        goto preparationFailed;
    }
    if (response.contains("Endstop y still triggered")) {
        m_preparationError = tr("Endstop y still triggered after retract.");
        goto preparationFailed;
    }
    if (response.contains("Endstop z still triggered")) {
        m_preparationError = tr("Endstop z still triggered after retract.");
        goto preparationFailed;
    }
    if (response.contains("!!")) {
        m_preparationError = tr("No trigger on probe.\nplease check level sensor.");
        goto preparationFailed;
    }

    do {
        sleep(1);
    } while (!m_probeDone);
    m_probeDone = false;
    m_probeActive = false;
    qDebug() << __func__ << "probe calibrate z: " << m_probeZ;
    m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
    if (m_cancelPreparation) {
        goto preparationFailed;
    }

    m_serial->sendGcodeCmd("M106 P0 S255", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 F3000", true, API_TYPE_0, false, false);
    {
        const float probeHeight = m_probeZ + 0.15;
        m_serial->sendGcodeCmd("G1 X-10 Y111 Z" + QString().number(probeHeight) + " F3000",
                               true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X20 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X20 Y110 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X0 Y110 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X0 Y109 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X20 Y109 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X-10 Y108 F1200", true, API_TYPE_0, false, false);
        const float finishHeight = probeHeight - 0.1;
        m_serial->sendGcodeCmd("G1 Z" + QString().number(finishHeight) + " F3000",
                               true, API_TYPE_0, false, false);
    }
    m_serial->setRightNozzleTemp(120);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
        if (m_cancelPreparation) {
            break;
        }
    }
    sleep(1);
    if (m_cancelPreparation) {
        goto preparationFailed;
    }

    for (int attempt = 0; attempt < 5; ++attempt) {
        m_meshRow = 0;
        m_meshColumn = 0;
        for (auto &point : m_mesh) {
            point[0] = 0;
            point[1] = 0;
            point[2] = 0;
        }
        m_serial->sendGcodeCmd("G1 X-20 Y107 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 Z5 F6000", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        if (m_cancelPreparation) {
            goto preparationFailed;
        }
        if (!m_serial->checkLevelPinStatus()) {
            m_preparationError = tr("Level probe can not clear.\nPlease check the level probe.");
            goto preparationFailed;
        }
        system("echo 3 > /proc/sys/vm/drop_caches");
        sleep(3);
        response = m_serial->cmdBedCalibration();
        if (response.contains("No trigger")) {
            m_preparationError = tr("No trigger on probe.\nplease check level sensor.");
            goto preparationFailed;
        }
        if (response.contains("Probe triggered prior to movement")) {
            m_preparationError = tr("Probe triggered prior to movement.\nplease check level sensor.");
            goto preparationFailed;
        }
        if (response.contains("!!")) {
            m_preparationError = tr("No trigger on probe.\nplease check level sensor.");
            goto preparationFailed;
        }
        if (m_cancelPreparation) {
            m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            goto preparationFailed;
        }

        float heights[25] = {};
        for (int i = 0; i < 25; ++i) {
            heights[i] = (m_mesh[i][0] + m_mesh[i][1] + m_mesh[i][2]) / 3.0f;
            qDebug() << __func__ << "value: " << heights[i];
        }
        const QString meshOutput = m_serial->sendGcodeCmd("BED_MESH_OUTPUT PGP=0",
                                                          true, API_TYPE_0, false, false);
        qDebug() << __func__ << "mesh_output: " << meshOutput;
        for (int end = 24; end >= 0; --end) {
            for (int i = 0; i < end; ++i) {
                if (heights[i] > heights[i + 1]) {
                    qSwap(heights[i], heights[i + 1]);
                }
            }
        }
        if (!(heights[0] > 4.0f) && !(heights[24] - heights[0] > 4.0f)) {
            m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=default", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            saveLevelPrintData();
            m_serial->sendGcodeCmd("M106 P0 S0", true, API_TYPE_0, false, false);
            m_levelComplete = true;
            m_serial->sendGcodeCmd("G1 Z5 F800", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("G1 X100 Y105 F6000", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            return;
        }
        m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    }
    m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=MESH_DATA", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M106 P0 S0", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F800", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X100 Y105 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    m_levelComplete = false;
    return;
}
