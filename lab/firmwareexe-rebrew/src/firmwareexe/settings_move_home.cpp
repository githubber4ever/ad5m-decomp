// Draft for 0x0007e194 (_ZN8Settings20on_move_home_clickedEv)
#include <pthread.h>
#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_smh() { return __func__; }

enum Move_Mode { MOVE_MODE_HOME = 4 };
enum Machine_Status { MACHINE_STATUS_1 = 1 };

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    void setMoveMode(Move_Mode mode);
    void setMainMachineStatus(Machine_Status status);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
};

extern void *pthreadGoHome(void *);

class Settings : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    bool checkAllowOperation();
    void on_move_home_clicked();
};

void Settings::on_move_home_clicked()
{
    if (!checkAllowOperation())
        return;
    MainWindow::instMainWindow->setMoveMode(MOVE_MODE_HOME);
    MainWindow::instMainWindow->setMainMachineStatus(MACHINE_STATUS_1);
    WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Homing, please wait."), 0);
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();

    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadGoHome, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}
