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
    void setNozzleHeat(int val);
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
};

namespace Ui {
class MoreInfo {
public:
    char pad3[0x120];
    QLabel *nozzleCountLabel;    // +0x120
    char pad4[0x130 - 0x124];
    QLineEdit *nozzleLimitEdit;  // +0x130
    QLineEdit *nozzleHeatEdit;   // +0x134
};
} // namespace Ui

class MoreInfo : public QDialog {
public:
    void slot_checkNozzleTemperature();

    Ui::MoreInfo *ui;       // +0x14
    SerialObject *m_serial; // +0x18
};

static const char *__attribute__((used)) s_rodata_anchor() { return __FUNCTION__; }

// ADDRESS: FIRMWAREEXE 0x00091bdc
// SYMBOL: _ZN8MoreInfo27slot_checkNozzleTemperatureEv
void MoreInfo::slot_checkNozzleTemperature() {
    int realTemp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
    int targetTemp = (int)MainWindow::instMainWindow->getNozzleRightTargetTemp();
    if (targetTemp < 1.0) {
        int limit = ui->nozzleLimitEdit->text().toInt();
        if (realTemp <= limit) {
            m_serial->setNozzleHeat(ui->nozzleHeatEdit->text().toInt());
            sleep(1);
        }
        QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
        return;
    }
    if (realTemp >= targetTemp) {
        m_serial->setNozzleHeat(0);
        sleep(5);
        int count = ui->nozzleCountLabel->text().toInt();
        count++;
        qDebug() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "count: " << count;
        ui->nozzleCountLabel->setText(QString().number(count));
        update();
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}
