// Draft for 0x001122e8 (_ZN13NetworkStatic11eventFilterEP7QObjectP6QEvent)
#include <stdint.h>

#include <QtCore/QEvent>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_nsef() { return __func__; }

class Keyboard : public QDialog {
public:
    Keyboard(bool b1, QString text, QString title, bool b2, bool b3, int minLen, int maxLen, QString hint, QWidget *parent = 0);
};

namespace Ui {
class NetworkStatic {
public:
    uint8_t pad_00[0x04];
    QLabel *labelIp;      // +0x04
    QLabel *labelDns;     // +0x08
    QLabel *editIp;       // +0x0c
    QLabel *editDns;      // +0x10
    QLabel *labelNetmask; // +0x14
    QLabel *editGateway;  // +0x18
    QLabel *editNetmask;  // +0x1c
    QLabel *labelGateway; // +0x20
};
} // namespace Ui

class NetworkStatic : public QDialog {
public:
    Ui::NetworkStatic *ui; // +0x14
    bool m_inputEnabled;   // +0x18
    uint8_t pad_19[0x1c - 0x19];
    int m_editType;        // +0x1c

    virtual bool eventFilter(QObject *watched, QEvent *event);
};

bool NetworkStatic::eventFilter(QObject *watched, QEvent *event)
{
    if (!m_inputEnabled) {
        return false;
    }

    QString title = "";
    QString text = "";

    if (watched == ui->editIp) {
        m_editType = 1;
        title = ui->labelIp->text();
        text = ui->editIp->text();
    } else if (watched == ui->editGateway) {
        m_editType = 2;
        title = ui->labelGateway->text();
        text = ui->editGateway->text();
    } else if (watched == ui->editNetmask) {
        m_editType = 3;
        title = ui->labelNetmask->text();
        text = ui->editNetmask->text();
    } else if (watched == ui->editDns) {
        m_editType = 4;
        title = ui->labelDns->text();
        text = ui->editDns->text();
    } else {
        return false;
    }

    if (event->type() == QEvent::MouseButtonPress) {
        Keyboard *kb = new Keyboard(m_editType != 0, text, title, false, false, 0, 30, "", 0);
        connect(kb, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
        kb->show();
    }
    return false;
}
