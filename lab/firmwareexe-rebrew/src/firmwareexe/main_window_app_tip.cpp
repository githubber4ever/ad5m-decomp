#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>

enum Icon_Type { Icon_Type_1 = 1 };

class Config {
public:
    bool getCheckAppFrist();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui;

    ConfirmDialog(Icon_Type, QString, QString, QWidget *);
    void setLabelText(Icon_Type, QString);

    static QString tr(const char *text) { return staticMetaObject.tr(text, nullptr); }
};

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    void checkAppTip();
};

extern "C" void _ZN7QString4freeEPNS_4DataE(QString::DataPtr);

union AppTipMessage {
    QString text;
    AppTipMessage(const QMetaObject &meta, const char *message) : text(meta.tr(message, 0)) {}
    ~AppTipMessage() {}
};

struct AppTipCleanup {
    QString *text;
    ~AppTipCleanup() {
        if (text)
            text->~QString();
    }
};

// ADDRESS: FIRMWAREEXE 0x00044b60
// SYMBOL: _ZN10MainWindow11checkAppTipEv
void MainWindow::checkAppTip() {
    if (!getConfigFile()->configFile()->getCheckAppFrist()) {
        return;
    }
    AppTipMessage msg(MainWindow::staticMetaObject, "Please upgrade the slicer software to version V1.7.3 or later.");
    AppTipCleanup cleanup{&msg.text};
    if (!ConfirmDialog::instConfirmDialog)
        goto construct;
    ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg.text);

present:
    ConfirmDialog::instConfirmDialog->show();
    if (!msg.text.data_ptr()->ref.deref())
        _ZN7QString4freeEPNS_4DataE(msg.text.data_ptr());
    cleanup.text = nullptr;
    return;

construct:
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg.text), ConfirmDialog::tr("Ok"), 0);
    goto present;
}
