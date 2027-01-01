#include <QtCore/QEvent>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <cstdint>

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    Keyboard(bool, QString, QString, bool, bool, int, int, QString, QWidget *parent = 0);
    uint8_t pad[0xc8 - sizeof(QDialog)];
};

namespace Ui {
class NetworkStatic {
public:
    QWidget *network_static_widget; // +0x00
    QLabel *labelIp;                // +0x04
    QLabel *labelDns;               // +0x08
    QLabel *editIp;                 // +0x0c
    QLabel *editDns;                // +0x10
    QLabel *labelNetmask;           // +0x14
    QLabel *editGateway;            // +0x18
    QLabel *editNetmask;            // +0x1c
    QLabel *labelGateway;           // +0x20
    QPushButton *help;              // +0x24
    QToolButton *switchStatic;      // +0x28
    QLabel *label;                  // +0x2c
    QPushButton *title;             // +0x30
};
} // namespace Ui

class NetworkStatic : public QDialog {
public:
    bool eventFilter(QObject *watched, QEvent *event);

private:
    Ui::NetworkStatic *ui; // +0x14
    bool m_field18;        // +0x18
    int m_editType;        // +0x1c
    bool m_manualStatus;   // +0x20
};

// Draft for 0x001122e8 (_ZN13NetworkStatic11eventFilterEP7QObjectP6QEvent); 890/890 B, 318/317 insns, ratio 0.765 with hot-bb-frequency-fraction=10000.
bool NetworkStatic::eventFilter(QObject *watched, QEvent *event)
{
    if (!m_field18)
        return false;

    QString text = "";
    QString title = "";
    if (watched == ui->editIp) {
        if (event->type() != QEvent::MouseButtonPress)
            return false;
        m_editType = 6;
        title = ui->labelIp->text();
        text = ui->editIp->text();
    } else if (watched == ui->editGateway) {
        if (event->type() != QEvent::MouseButtonPress)
            return false;
        m_editType = 7;
        title = ui->labelGateway->text();
        text = ui->editGateway->text();
    } else if (watched == ui->editNetmask) {
        if (event->type() != QEvent::MouseButtonPress)
            return false;
        m_editType = 9;
        title = ui->labelNetmask->text();
        text = ui->editNetmask->text();
    } else if (watched == ui->editDns) {
        if (event->type() != QEvent::MouseButtonPress)
            return false;
        m_editType = 8;
        title = ui->labelDns->text();
        text = ui->editDns->text();
    } else {
        return false;
    }

    if (Keyboard::instKeyboard == nullptr) {
        Keyboard::instKeyboard = new Keyboard(false, text, title, m_editType != 8, false, 0, 30, "", nullptr);
        connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
        Keyboard::instKeyboard->show();
    }
    return true;
}
