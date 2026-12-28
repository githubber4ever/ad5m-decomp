#include <unistd.h>

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

class SerialObject {
public:
    void setPlatformHeat(int val);
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    float getBedRealTemp();
    float getBedTargetTemp();
};

namespace Ui {
class MoreInfo {
public:
    char pad3[0xf4];
    QLabel *bedCountLabel;    // +0xf4
    char pad4[0x104 - 0xf8];
    QLineEdit *bedLimitEdit;  // +0x104
    QLineEdit *bedHeatEdit;   // +0x108
};
} // namespace Ui

class MoreInfo : public QDialog {
public:
    void slot_checkBedTemperature();

    Ui::MoreInfo *ui;       // +0x14
    SerialObject *m_serial; // +0x18
};

static const char *__attribute__((used)) s_rodata_anchor() { return __FUNCTION__; }

// ADDRESS: FIRMWAREEXE 0x00091978
// SYMBOL: _ZN8MoreInfo24slot_checkBedTemperatureEv
void MoreInfo::slot_checkBedTemperature() {
    float realTemp = MainWindow::instMainWindow->getBedRealTemp();
    float targetTemp = MainWindow::instMainWindow->getBedTargetTemp();
    if (targetTemp < 1.0f) {
        int limit = ui->bedLimitEdit->text().toInt();
        if (realTemp <= limit) {
            m_serial->setPlatformHeat(ui->bedHeatEdit->text().toInt());
            sleep(1);
        }
        QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
        return;
    }
    if (realTemp >= targetTemp) {
        m_serial->setPlatformHeat(0);
        sleep(5);
        int count = ui->bedCountLabel->text().toInt();
        count++;
        qDebug() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "count: " << count;
        ui->bedCountLabel->setText(QString().number(count));
        update();
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}
