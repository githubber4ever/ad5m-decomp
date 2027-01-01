// Draft for 0x001a15a8 (_ZN11MachineInfo18on_btnLogs_clickedEv)
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_mibl() { return __func__; }

enum Icon_Type {
    ICON_TYPE_0 = 0,
    ICON_TYPE_1 = 1,
    ICON_TYPE_2 = 2
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1a9 - 0x14];
    bool m_bUsbExist; // +0x1a9
};

extern void *pthreadCopyLogfiles(void *);

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void on_btnLogs_clicked();
};

void MachineInfo::on_btnLogs_clicked() {
    if (!MainWindow::instMainWindow->m_bUsbExist) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Please insert USB Disk !"), tr("Ok"), NULL);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying logs,please wait...");
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying logs,please wait..."), NULL);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadCopyLogfiles, this);
    if (ret != 0) {
        qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "pthread size: " << (unsigned int)stacksize;
    pthread_detach(pid);
}
