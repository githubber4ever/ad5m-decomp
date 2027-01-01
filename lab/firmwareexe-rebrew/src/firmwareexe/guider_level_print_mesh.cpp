#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_guider_level_print_mesh_rodata_anchor() { return __func__; }

enum APIType { API_TYPE_0 = 0 };
enum Icon_Type { ICON_WARN = 1 };

class SerialObject {
public:
    void setPlatformHeat(int temperature);
    void setRightNozzleTemp(int temperature);
    QString sendGcodeCmd(QString command, bool wait, APIType api, bool flag1, bool flag2);
    void setCanPoweroff(bool enabled);
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    static QString tr(const char *text) { return staticMetaObject.tr(text, nullptr); }

    ConfirmDialog(Icon_Type icon, QString message, QString button, QWidget *parent);
    void setLabelText(Icon_Type icon, QString message);

private:
    char reserved[0x18 - sizeof(QDialog)];
};

class Config {
public:
    void setLevelPrintPointZ(float value);
    void setCheckZFrist(bool enabled);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

struct GuiderMeshUi {
    QWidget *w00;
    void *reserved04;
    QWidget *w08;
    void *reserved0c[5];
    QWidget *w20;
    QWidget *w24;
    void *reserved28[2];
    QWidget *w30;
    QWidget *w34;
    QWidget *w38;
    QWidget *w3c;
    QWidget *w40;
    QWidget *w44;
    void *reserved48;
    QWidget *w4c;
    QWidget *w50;
};

struct BedPt {
    float a;
    float b;
    float c;
};

class GuiderLevelPrint : public QDialog {
    GuiderMeshUi *ui;
    SerialObject *m_serial;
    BedPt m_pts[25];
    int m_148;
    int m_14c;
    QTimer *m_timer;
    int m_154;
    int m_158;
    bool m_15c;
    bool m_15d;
    unsigned char reserved15e[6];
    bool m_164;

public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *text) { return staticMetaObject.tr(text, nullptr); }

    void slot_doAutoCalibrationMesh(QString message);
};

// Draft for 0x00191e58 (_ZN16GuiderLevelPrint26slot_doAutoCalibrationMeshE7QString)
void GuiderLevelPrint::slot_doAutoCalibrationMesh(QString message)
{
    QString tip;
    m_15c = false;
    m_15d = false;
    m_serial->setPlatformHeat(0);
    m_serial->setRightNozzleTemp(0);
    m_serial->sendGcodeCmd("G1 Z100 F3000", true, API_TYPE_0, false, false);

    if (message.contains("No trigger")) {
        tip = tr("No trigger on probe.\nplease check level sensor.");
    } else if (message.contains("Probe triggered prior to movement")) {
        tip = tr("Probe triggered prior to movement.\nplease check level sensor.");
    } else if (message.contains("Endstop x still triggered")) {
        tip = tr("Endstop x still triggered after retract.");
    } else if (message.indexOf("Endstop y still triggered") != -1) {
        tip = tr("Endstop y still triggered after retract.");
    } else if (message.indexOf("Endstop z still triggered") != -1) {
        tip = tr("Endstop z still triggered after retract.");
    } else if (message.indexOf("!!") != -1) {
        tip = tr("No trigger on probe.\nplease check level sensor.");
    } else {
        float points[25] = {};
        for (int i = 0; i < 25; ++i) {
            points[i] = (m_pts[i].a + m_pts[i].b + m_pts[i].c) / 3.0f;
            qDebug() << __FUNCTION__ << "value: " << points[i];
        }
        for (int last = 24; last >= 0; --last) {
            for (int i = 0; i < last; ++i) {
                if (points[i] > points[i + 1]) {
                    float tmp = points[i];
                    points[i] = points[i + 1];
                    points[i + 1] = tmp;
                }
            }
        }
        if (!(points[0] > 4.0f) && !(points[24] - points[0] > 4.0f)) {
            ui->w34->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->w40->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->w38->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
            ui->w4c->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
            ui->w44->setStyleSheet("font:20px;border:0px;color:#288C5D");
            ui->w30->setStyleSheet("font:20px;border:0px;color:#288C5D");
            ui->w3c->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
            ui->w50->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
            const float center = (m_pts[12].a + m_pts[12].b + m_pts[12].c) / 3.0f;
            getConfigFile()->configFile()->setLevelPrintPointZ(center);
            getConfigFile()->configFile()->setCheckZFrist(false);
            m_serial->sendGcodeCmd("BED_MESH_PROFILE SAVE=MESH_DATA", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
            QTimer::singleShot(100, this, SLOT(preTestShaper()));
            return;
        }
        m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
        ui->w00->setVisible(true);
        m_timer->stop();
        ui->w24->setVisible(false);
        m_154 = 0;
        ui->w20->setVisible(false);
        ui->w08->setVisible(true);
        m_serial->setCanPoweroff(true);
        m_164 = false;
        return;
    }

    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, tip);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, QString(tip), ConfirmDialog::tr("Ok"), nullptr);
    }
    ConfirmDialog::instConfirmDialog->setVisible(true);
    repaint();
    QCoreApplication::processEvents();
    m_serial->sendGcodeCmd("G1 Z100 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    ui->w00->setVisible(true);
    m_timer->stop();
    ui->w24->setVisible(false);
    m_154 = 0;
    m_serial->setCanPoweroff(true);
    ui->w20->setVisible(false);
    ui->w08->setVisible(true);
}
