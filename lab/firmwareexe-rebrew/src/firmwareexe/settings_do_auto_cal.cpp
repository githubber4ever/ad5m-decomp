#include <pthread.h>
#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_dac() { return __func__; }

enum APIType {
    API_0 = 0
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

void *pthreadSettingsCalibration(void *arg);

class SerialObject {
public:
    bool checkLevelPinStatus();
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_0, bool b2 = false, bool b3 = false);
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class Ui_Settings {
public:
    uint8_t pad00[0xb4];
    QWidget *readyWidget;        // +0xb4
    uint8_t padb8[0xd8 - 0xb8];
    QWidget *calibrateWidget;    // +0xd8
    uint8_t paddc[0x108 - 0xdc];
    QLabel *remain;              // +0x108
    uint8_t pad10c[0x174 - 0x10c];
    QWidget *errorWidget;        // +0x174
};

class Settings : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    SerialObject *m_serial;          // +0x14
    Ui_Settings *ui;                 // +0x18
    QTimer *m_timer;                 // +0x1c
    uint8_t pad20[0x48 - 0x20];
    int m_remainSeconds;             // +0x48
    uint8_t pad4c[0x1e8 - 0x4c];
    bool m_calibrating;              // +0x1e8

    void setCalibratonButtonEnable(bool enable, bool status);
    void doAutoCalibration();
};

// Draft for 0x0007dcf0 (_ZN8Settings17doAutoCalibrationEv)
void Settings::doAutoCalibration()
{
    QString msg = "";
    if (!m_serial->checkLevelPinStatus()) {
        msg = tr("Level probe can not clear.\nPlease check the level probe.");
        if (!ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        m_serial->sendGcodeCmd("G1 Z150 F6000", true, API_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_0, false, false);
        ui->readyWidget->setVisible(true);
        ui->calibrateWidget->setVisible(false);
        ui->errorWidget->setVisible(false);
        m_timer->stop();
        m_remainSeconds = 0;
        m_calibrating = false;
        ui->remain->setVisible(false);
        setCalibratonButtonEnable(true, false);
        return;
    }

    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadSettingsCalibration, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}
