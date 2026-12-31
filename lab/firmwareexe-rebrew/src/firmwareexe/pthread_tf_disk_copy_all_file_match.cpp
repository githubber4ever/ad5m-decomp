#include <stdint.h>
#include <QtCore/QString>
static const QString ICON_PATH = ":/res/icon/";
#include <iostream>
namespace mqtt {
static const std::string VERSION_STR = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}
#include <QtCore/QCryptographicHash>
#include <QtCore/QDir>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QFont>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>
#include <cstdlib>
#include <functional>
#include <QtCore/QDebug>
#include <QtCore/QCoreApplication>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QToolButton>
#include <climits>
#include <list>
#include <pthread.h>
#include <string>
#include <unistd.h>
#include <vector>

// Keep the function-name strings in the Thumb literal pool.
static const char *__attribute__((used)) deleteDialogLogAnchor()
{
    return __func__;
}

namespace ffsdk {
enum FileType { TYPE_NONE, TYPE_FILE, TYPE_DIR };

struct FileInfo {
    FileType type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static bool exists(const std::string &path);
    static int remove(const std::string &path);
    static int removeDir(const std::string &path, bool force);
    static int copy(const std::string &src, const std::string &dst, const std::function<void(int, int)> &cb = std::function<void(int, int)>());
    static int entryList(std::vector<FileInfo> &files, const std::string &path,
                         bool recursive, bool includeSpecial, bool sort,
                         const std::string &pattern, const std::vector<std::string> &suffixes);
};

class Zip {
public:
    static int uncompress(const std::string &source, const std::string &destination, const std::string &password);
};
}

enum ShowFilesFromWhere { SHOW_FILES_USB, SHOW_FILES_LOCAL, SHOW_FILES_QUEUE };
enum Icon_Type { ICON_TYPE_0, ICON_TYPE_1, ICON_TYPE_2 };

long long check_free_space(const char *path);
void *pthreadTFDiskCopyAllFile(void *context);
QPixmap readFileGetPixmap(const QString &path, int width, int height, bool flag);

class SelectDialog : public QDialog {
    uint32_t pad[(0x18 - sizeof(QDialog)) / 4]; static_assert(sizeof(QDialog) == 0x14, "");

public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    SelectDialog(Icon_Type icon, QString message, QString yes, QString no, QWidget *parent);
};

class WaitMovieDialog : public QDialog {
    uint32_t pad[(0x28 - sizeof(QDialog)) / 4]; static_assert(sizeof(QDialog) == 0x14, "");

public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString message, QWidget *parent);
    void setLabelText(QString message);
};

class PreBuild : public QDialog {
    uint32_t pad[(0x80 - sizeof(QDialog)) / 4]; static_assert(sizeof(QDialog) == 0x14, "");

public:
    static PreBuild *instPreBuild;
    PreBuild(ShowFilesFromWhere fromWhere, QString fileName, QWidget *parent);
};

class Print {
public:
    static Print *instPrint;
};

class MainWindow : public QWidget {
    uint32_t pad[(0x1a8 - sizeof(QWidget)) / 4]; bool pad1a8; static_assert(sizeof(QWidget) == 0x14, "");

public:
    static MainWindow *instMainWindow;
    bool m_bUsbExist;
    QString getPrintFileName();
    void mainUploadFileList();
    void showPrintWidget(QString fileName, bool flag1, bool flag2, int type);
};


struct MFConfig {
    int f00;
    QString s04;
    QString s08;
};
void read3mfConfig(QString path, QMap<int, MFConfig> &configMap);
class Config {
public:
    void updateFileModifyTime(const std::string &path);
};
class GetConfigFile {
public:
    Config *configFile();
};
extern GetConfigFile *getConfigFile();
extern bool g_isFail;
extern bool g_isUsbRemove;

struct FileListClickUi_unused {
    uint32_t pad00[6];
    QToolButton *back;
    uint32_t pad1c[21];
    QToolButton *pageLabel;
    QToolButton *up;
    QToolButton *down;
    QToolButton *select;
    uint32_t pad80[3];
    QToolButton *selectCancel;
    uint32_t pad90[3];
    QToolButton *selectAllBtn;
};

class Ui_ShowFileList {
public:
    QWidget *widget;
    QWidget *widgetFile;
    QLabel *label2;
    QCheckBox *box2;
    QToolButton *tbtn2;
    QCheckBox *box5;
    QToolButton *back;
    QToolButton *tbtn3;
    QToolButton *tbtn4;
    QToolButton *tbtn5;
    QCheckBox *printed2;
    QLabel *label3;
    QLabel *label6;
    QCheckBox *box3;
    QCheckBox *printed4;
    QToolButton *tbtn1;
    QCheckBox *printed3;
    QCheckBox *box6;
    QLabel *label4;
    QLabel *label5;
    QCheckBox *printed6;
    QLabel *label1;
    QCheckBox *box1;
    QCheckBox *box4;
    QToolButton *tbtn6;
    QCheckBox *printed1;
    QCheckBox *printed5;
    QWidget *pageWidget;
    QToolButton *label;
    QToolButton *up;
    QToolButton *down;
    QGroupBox *groupBox;
    QToolButton *select;
    QToolButton *listChara;
    QToolButton *listTime;
    QGroupBox *groupBox2;
    QToolButton *selectCancel;
    QToolButton *deleteBtn;
    QToolButton *copyBtn;
    QToolButton *selectAllBtn;
    QWidget *widget_2;
    QToolButton *local;
    QToolButton *usb;

    void setupUi(QDialog *ShowFileList);
    void retranslateUi(QDialog *ShowFileList);
};




class ConfirmDialog : public QDialog {
    uint32_t pad[(0x18 - sizeof(QDialog)) / 4]; static_assert(sizeof(QDialog) == 0x14, "");
public:
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent);
    void setLabelText(Icon_Type icon, QString msg);
};
class UncompressDialog : public QDialog {
    uint32_t pad[(0x28 - sizeof(QDialog)) / 4]; static_assert(sizeof(QDialog) == 0x14, "");
public:
    static UncompressDialog *instUncompressDialog;
    UncompressDialog(QString msg, QWidget *parent);
    void setLabelText(QString msg);
};
class ProgressDialog : public QDialog {
    uint32_t pad[(0x28 - sizeof(QDialog)) / 4]; static_assert(sizeof(QDialog) == 0x14, "");
public:
    static ProgressDialog *instProgressDialog;
    ProgressDialog(QString msg, QWidget *parent);
    void setValue(int val);
};
void CopyProgressCBResult(int a, int b);
void *pthreadUncompress(void *arg);

class ShowFileList : public QDialog {
    static_assert(sizeof(QDialog) == 0x14, "");
    QList<QString> m_selectedList;
    QList<QPair<QString, QString>> m_copyTasks;
    QStringList m_printedList;
    std::vector<ffsdk::FileInfo> m_queue;
    ShowFilesFromWhere m_fromWhere;
    bool m_bUsbRemoving;
    bool m_flag31;
    bool m_bSubDir;
    bool m_bPreBuildCopy;
    int m_printType;
    QString m_curPath;
    bool m_flag3c;
    bool m_needsThumbnail;
    uint16_t pad3e;
    Ui_ShowFileList *ui;
    QToolButton *m_clickBtns[6];
    QLabel *m_bgFrames[6];
    QCheckBox *m_checkBox[6];
    QCheckBox *m_printedBox[6];
    std::vector<ffsdk::FileInfo> m_queueA;
    std::vector<ffsdk::FileInfo> m_queueB;
    int m_sortType;
    QString m_diskPath;
    int m_totalFiles;
    int m_curPage;
    int m_totalPages;
    int m_copyTotalSize;
    int m_copyFinishSize;
    bool m_bSelectMode;
    bool m_bSelectAll;

    void showFileBusyDialog();
    void getDiskFileList(QString path);
    QString DatetimeToString(long timestamp);
    void prepareShowWidget();
    friend void *pthreadTFDiskCopyAllFile(void *context);
public:
    void startPthreadUncompress();
private:
public:
    void startUncompress();
private:
    void copyFail();
    void copySuccessful();
    QString getMd5(QString path);
    QString currentRootPath();
    void on_back_clicked();
    void oneButtonDialogShow(QString message, QString button);
    int removeSelectItem(const QString &path);
    void refreshAfterDelete();
    void refreshCheckBox(int index, const QString &path);
    void visibleBtn(bool visible);
    QString copyDestRoot();
    long long buildCopyTaskList();

public:
    static const QMetaObject staticMetaObject;

    static QString tr(const char *text) { return staticMetaObject.tr(text, 0); }
    void slot_click_btn_clicked();
    void on_deleteBtn_clicked();
    void on_copyBtn_clicked();
    void on_up_pressed();
    void on_down_pressed();
    void showFileMsgToWidget();
    void sig_endUncompress();
    void sig_copyFail();
    void sig_copySuccessful();
    static ShowFileList *instShowFileList;
    ShowFileList(ShowFilesFromWhere fromWhere, QWidget *parent = 0);
    ~ShowFileList();
    void disableBox();
    void visibleBox(bool visible);
    void selectBox(bool checked);
    void slot_click_btn_pressed();
    void slot_click_btn_released();
    void showWidget();
    void on_listTime_pressed();
    void on_listTime_released();
    void on_listChara_pressed();
    void on_listChara_released();
    void on_select_clicked();
    void slot_copyFail();
    void on_selectCancel_clicked();
    void on_selectAllBtn_clicked();
    void getQueueListFile(std::vector<ffsdk::FileInfo> &out);
    void initRecord();
    void slot_usbRemove();
    void endUncompress();
    void preBuildCopy(QString file);
    void preBuildPrint(QString fileName, bool flag, int type);
    void slot_copySuccessful();
    void copyProcess(int cur, int total);
    void initSearchFileList();
    void initLocalFileWidget();
    void delayClose();
    void on_local_clicked();
    void initUsbFileWidget();
    void flashUDiskFileList(bool);
    void on_usb_clicked();
    void initReview(ShowFilesFromWhere fromWhere);
    void resetView();
    void preBuildRemove(QString file);
    void on_listTime_clicked();
    void on_listChara_clicked();
    void doEndUncompress();

};





ShowFileList *ShowFileList::instShowFileList = 0;


void ShowFileList::disableBox()
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setEnabled(false);
    }
}

// CONTEXT-ONLY (0x00067920 _ZN12ShowFileList10visibleBoxEb)


void ShowFileList::visibleBox(bool visible)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(visible);
    }
}

// CONTEXT-ONLY (0x00067940 _ZN12ShowFileList9selectBoxEb)


void ShowFileList::selectBox(bool checked)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(checked);
    }
}

// CONTEXT-ONLY (0x0006795c _ZN12ShowFileList10visibleBtnEb)


void ShowFileList::visibleBtn(bool visible)
{
    for (int i = 0; i < 6; ++i) {
        m_clickBtns[i]->setVisible(visible);
        m_bgFrames[i]->setVisible(visible);
    }
}

// CONTEXT-ONLY (0x00067988 _ZN12ShowFileList22slot_click_btn_pressedEv)


void ShowFileList::slot_click_btn_pressed()
{
    QToolButton *btn = (QToolButton *)sender();
    for (int i = 0; i < 6; ++i) {
        if (btn == m_clickBtns[i]) {
            btn->setStyleSheet("background-color: #343434;border:0px ;font: 20px;border-top-right-radius:5px;border-top-left-radius:5px;border-bottom-right-radius:0px;border-bottom-left-radius:0px;");
            m_bgFrames[i]->setStyleSheet("border:0px solid;background-color: #343434;color:#FFFFFF;font:16px;border-bottom-right-radius:5px;border-bottom-left-radius:5px;border-top-right-radius:0px;border-top-left-radius:0px;");
        }
    }
}

// CONTEXT-ONLY (0x00067a34 _ZN12ShowFileList23slot_click_btn_releasedEv)


void ShowFileList::slot_click_btn_released()
{
    for (int i = 0; i < 6; ++i) {
        m_clickBtns[i]->setStyleSheet("background-color: #3E3E3E;border:0px ;font: 20px;border-top-right-radius:5px;border-top-left-radius:5px;border-bottom-right-radius:0px;border-bottom-left-radius:0px;");
        m_bgFrames[i]->setStyleSheet("border:0px solid;background-color: #3E3E3E;color:#FFFFFF;font:16px;border-bottom-right-radius:5px;border-bottom-left-radius:5px;border-top-right-radius:0px;border-top-left-radius:0px;");
    }
}

// CONTEXT-ONLY (0x00067acc _ZN12ShowFileList18showFileBusyDialogEv)


void ShowFileList::showFileBusyDialog() {
    QString msg = tr("Printing,operation not allowed.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// CONTEXT-ONLY (0x00067be4 _ZN12ShowFileList10showWidgetEv)


void ShowFileList::showWidget()
{
    setVisible(true);
}

// CONTEXT-ONLY (0x00067bec _ZN12ShowFileList16DatetimeToStringEl)


QString ShowFileList::DatetimeToString(long datetime)
{
    time_t tt = (time_t)datetime;
    char month[4];
    char day[4];
    char hour[4];
    char minute[4];
    char second[4];
    char year[8];
    char result[20];
    tm *t = localtime(&tt);
    int y = t->tm_year + 1900;
    int mo = t->tm_mon + 1;
    int d = t->tm_mday;
    int h = t->tm_hour;
    int mi = t->tm_min;
    int s = t->tm_sec;
    sprintf(year, "%d", y);
    sprintf(month, "%d", mo);
    sprintf(day, "%d", d);
    sprintf(hour, "%d", h);
    sprintf(minute, "%d", mi);
    if (minute[1] == '\0') {
        char c = minute[0];
        minute[2] = minute[1];
        minute[0] = '0';
        minute[1] = c;
    }
    sprintf(second, "%d", s);
    if (second[1] == '\0') {
        char c = second[0];
        second[2] = second[1];
        second[0] = '0';
        second[1] = c;
    }
    sprintf(result, "%s-%s-%s %s:%s:%s", year, month, day, hour, minute, second);
    return QString(result);
}

// CONTEXT-ONLY (0x00067ce0 _ZN12ShowFileList15currentRootPathEv)


QString ShowFileList::currentRootPath()
{
    if (m_fromWhere == 2)
        return QString("/data");
    if (m_fromWhere == 0)
        return QString("/mnt");
    return QString("/usr/data");
}

// CONTEXT-ONLY (0x00067d2c _ZN12ShowFileList12copyDestRootEv)


QString ShowFileList::copyDestRoot()
{
    if (m_fromWhere == 1)
        return QString("/mnt");
    if (m_fromWhere == 0)
        return QString("/usr/data");
    return QString("");
}

// CONTEXT-ONLY (0x00067d78 _ZN12ShowFileList19oneButtonDialogShowE7QStringS0_)


void ShowFileList::oneButtonDialogShow(QString msg, QString btnText)
{
    if (ConfirmDialog::instConfirmDialog == 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, msg, btnText, 0);
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, msg);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY (0x00067e68 _ZN12ShowFileList19on_listTime_pressedEv)


void ShowFileList::on_listTime_pressed()
{
    if (m_sortType == 2) {
        ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeA_c.png"));
    } else if (m_sortType == 3) {
        ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeD_c.png"));
    } else {
        ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeD_c.png"));
    }
}

// CONTEXT-ONLY (0x00068020 _ZN12ShowFileList20on_listTime_releasedEv)


void ShowFileList::on_listTime_released()
{
}

// CONTEXT-ONLY (0x00068024 _ZN12ShowFileList20on_listChara_pressedEv)


void ShowFileList::on_listChara_pressed()
{
    if (m_sortType == 0) {
        ui->listChara->setIcon(QIcon(ICON_PATH + "build/charA_c.png"));
    } else if (m_sortType == 1) {
        ui->listChara->setIcon(QIcon(ICON_PATH + "build/charD_c.png"));
    } else {
        ui->listChara->setIcon(QIcon(ICON_PATH + "build/charD_c.png"));
    }
}

// CONTEXT-ONLY (0x000681e0 _ZN12ShowFileList21on_listChara_releasedEv)


void ShowFileList::on_listChara_released()
{
}

// COPY-ADDR: FIRMWAREEXE 0x000681e4
// COPY-SYM: _ZN12ShowFileList17on_select_clickedEv


void ShowFileList::on_select_clicked()
{
    ui->selectAllBtn->setStyleSheet(
        "border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    m_bSelectMode = !m_bSelectMode;
    if (m_bSelectMode) {
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->setChecked(false);
        }
        ui->groupBox->setVisible(false);
        ui->groupBox2->setVisible(true);
        int start = m_curPage * 6;
        int count = m_totalFiles - start;
        if (count > 6) {
            count = 6;
        } else if (count < 0) {
            return;
        } else if (count == 0) {
            return;
        }
        for (int i = 0; i < count; ++i) {
            m_checkBox[i]->setVisible(m_clickBtns[i]->isVisible());
        }
    } else {
        ui->groupBox->setVisible(true);
        ui->groupBox2->setVisible(false);
    }
}

// CONTEXT-ONLY (0x000682dc _ZN12ShowFileList13slot_copyFailEv)


void ShowFileList::slot_copyFail()
{
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->hide();
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
    m_bSelectMode = false;
    ui->groupBox->show();
    ui->groupBox2->hide();
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (ConfirmDialog::instConfirmDialog == 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Copy failed, please try again."), tr("Ok"), 0);
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, tr("Copy failed, please try again."));
    }
    ConfirmDialog::instConfirmDialog->show();
    QCoreApplication::processEvents();
    MainWindow::instMainWindow->mainUploadFileList();
    update();
}

// CONTEXT-ONLY (0x00068420 _ZN12ShowFileList23on_selectCancel_clickedEv)


void ShowFileList::on_selectCancel_clicked()
{
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    ui->groupBox->show();
    ui->groupBox2->hide();
    m_bSelectMode = false;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->hide();
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
}

// CONTEXT-ONLY (0x000684c4 _ZN12ShowFileList15refreshCheckBoxEiRK7QString)


void ShowFileList::refreshCheckBox(int idx, const QString &name)
{
    if ((unsigned int)idx > 5)
        return;
    if (!m_bSelectMode) {
        m_checkBox[idx]->setVisible(false);
        return;
    }
    m_checkBox[idx]->setChecked(m_selectedList.indexOf(name) >= 0);
    m_checkBox[idx]->setVisible(true);
}

// CONTEXT-ONLY (0x00068508 _ZN12ShowFileList23on_selectAllBtn_clickedEv)


void ShowFileList::on_selectAllBtn_clicked()
{
    if (m_bSelectAll) {
        m_bSelectAll = false;
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->setChecked(false);
        }
        m_selectedList.clear();
        ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    } else {
        m_bSelectAll = true;
        m_selectedList.clear();
        for (unsigned int i = 0; i < m_queue.size(); ++i) {
            if (m_queue[i].type == ffsdk::TYPE_FILE || m_queue[i].type == ffsdk::TYPE_DIR) {
                QString tmp;
                m_selectedList.append(QString::fromStdString(m_queue[i].name));
            }
        }
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->setChecked(true);
        }
        ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select_c.png);background-repeat: no-repeat;background-position: center;");
    }
    update();
}

// CONTEXT-ONLY (0x00068688 _ZN12ShowFileList16getQueueListFileERSt6vectorIN5ffsdk8FileInfoESaIS2_EE)


void ShowFileList::getQueueListFile(std::vector<ffsdk::FileInfo> &out)
{
    out = m_queue;
}

// CONTEXT-ONLY (0x00068694 _ZN12ShowFileListD1Ev)
ShowFileList::~ShowFileList()
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << "~ShowFileList";
    m_queue.clear();
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        delete m_checkBox[i];
        delete m_clickBtns[i];
        delete m_printedBox[i];
    }
    if (instShowFileList != 0) {
        instShowFileList = 0;
    }
    disconnect(MainWindow::instMainWindow, SIGNAL(sig_usbUnmount()), this, SLOT(slot_usbRemove()));
    delete ui;
}

// CONTEXT-ONLY (0x00068b08 _ZN12ShowFileList10initRecordEv)


void ShowFileList::initRecord()
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_printedList.clear();
}

// CONTEXT-ONLY (0x00068c14 _ZN12ShowFileList14slot_usbRemoveEv)


void ShowFileList::slot_usbRemove()
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__;
    if (m_fromWhere == SHOW_FILES_USB) {
        if (m_bUsbRemoving) {
            m_bUsbRemoving = false;
        } else {
            QTimer::singleShot(200, this, SLOT(delayClose()));
        }
    }
}

// COPY-ADDR: FIRMWAREEXE 0x00068d3c
// COPY-SYM: _ZN12ShowFileList22startPthreadUncompressEv


void ShowFileList::startPthreadUncompress()
{
    QString text = tr("Extracting file,please wait...");
    if (UncompressDialog::instUncompressDialog == NULL) {
        UncompressDialog::instUncompressDialog = new UncompressDialog(text, NULL);
    } else {
        UncompressDialog::instUncompressDialog->setLabelText(text);
    }
    UncompressDialog::instUncompressDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadUncompress, this) != 0) {
        QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// CONTEXT-ONLY (0x00069020 _ZN12ShowFileList13endUncompressEv)


void ShowFileList::endUncompress()
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__;
    sig_endUncompress();
}

// CONTEXT-ONLY (0x0006a2fc _ZN12ShowFileList12preBuildCopyE7QString)


long long ShowFileList::buildCopyTaskList() {
    m_copyTasks.clear();
    QString destRoot = copyDestRoot();
    if (destRoot.isEmpty()) {
        qCritical() << __FUNCTION__ << 1128 << "dest root empty, fromWhere:" << m_fromWhere;
        return -1;
    }
    std::vector<std::string> suffixs;
    suffixs.emplace_back(std::string(".g"));
    suffixs.emplace_back(std::string(".gx"));
    suffixs.emplace_back(std::string(".gcode"));
    suffixs.emplace_back(std::string(".3mf"));
    QList<QPair<QString, QString> > queue;
    for (int i = 0; i < m_selectedList.size(); ++i) {
        queue.append(qMakePair(m_selectedList.at(i), destRoot));
    }
    long long totalBytes = 0;
    while (!queue.isEmpty()) {
        QPair<QString, QString> item = queue.takeFirst();
        QString src = item.first;
        QString dstDir = item.second;
        if (src.isEmpty() || dstDir.isEmpty()) {
            continue;
        }
        QFileInfo fi(src);
        if (!fi.exists()) {
            qWarning() << __FUNCTION__ << 1156 << "src not exist, skip:" << src;
            continue;
        }
        if (!fi.isDir()) {
            if (m_copyTasks.size() >= 5000) {
                qCritical() << __FUNCTION__ << 1161 << "task count limit:" << 5000;
                return -1;
            }
            m_copyTasks.append(qMakePair(src, dstDir + "/" + fi.fileName()));
            totalBytes += fi.size();
            continue;
        } else {
            std::vector<ffsdk::FileInfo> children;
            if (ffsdk::FileManager::entryList(children, src.toStdString(), false, false, false, "", suffixs) != 0) {
                qCritical() << __FUNCTION__ << 1171 << "entryList fail:" << src;
                return -1;
            }
            for (size_t i = 0; i < children.size(); ++i) {
                queue.append(qMakePair(QString().fromStdString(children[i].name), dstDir));
            }
        }
    }
    qDebug() << __FUNCTION__ << 1178 << "task count:" << m_copyTasks.size() << "total bytes:" << totalBytes;
    return totalBytes;
}





// COPY-ADDR: FIRMWAREEXE 0x00069a80
// COPY-SYM: _ZN12ShowFileList18on_copyBtn_clickedEv
void ShowFileList::on_copyBtn_clicked()
{
    if (m_selectedList.isEmpty()) {
        oneButtonDialogShow(tr("Not select file."), tr("Confirm"));
        return;
    }
    if (!m_bPreBuildCopy) {
        SelectDialog::instSelectDialog = new SelectDialog(
            ICON_TYPE_1, tr("Copy file ?"), tr("Yes"), tr("No"), 0);
        if (SelectDialog::instSelectDialog->exec() != QDialog::Accepted)
            return;
    }

    pthread_t thread = 0;
    m_copyTotalSize = 0;
    m_copyFinishSize = 0;

    long long freeBytes;
    if (m_fromWhere == SHOW_FILES_LOCAL) {
        if (!MainWindow::instMainWindow->m_bUsbExist) {
            oneButtonDialogShow(tr("Please insert USB Disk !"), tr("Ok"));
            m_bSubDir = false;
            m_bPreBuildCopy = false;
            return;
        }
        freeBytes = check_free_space("/media");
    } else {
        const bool unsupported = copyDestRoot().isEmpty();
        if (unsupported) {
            qCritical() << __func__ << 1211 << "copy not support, fromWhere:" << m_fromWhere;
            oneButtonDialogShow(tr("Copy failed, please try again."), tr("Ok"));
            goto resetCopyState;
        }
        freeBytes = check_free_space("/data");
    }
    {
        const long long copyBytes = buildCopyTaskList();
        if (copyBytes < 0) {
            qCritical() << __func__ << 1224 << "build task list fail:" << copyBytes;
            oneButtonDialogShow(tr("Copy failed, please try again."), tr("Ok"));
            m_bSubDir = false;
            m_bPreBuildCopy = false;
            m_curPath = "";
            return;
        } else if (m_copyTasks.isEmpty()) {
            qDebug() << __func__ << 1233 << "no supported file to copy";
            oneButtonDialogShow(tr("No supported files to copy."), tr("Ok"));
        } else {
            m_copyTotalSize = copyBytes > INT_MAX ? INT_MAX : static_cast<int>(copyBytes);
            qDebug() << "fromWhere: " << m_fromWhere << " freeSpace:" << freeBytes
                     << " copyByte:" << copyBytes;
            if (freeBytes >= copyBytes) {
                if (WaitMovieDialog::instWaitMovieDialog) {
                    WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Copying file..."));
                } else {
                    WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying file..."), 0);
                }
                WaitMovieDialog::instWaitMovieDialog->setVisible(true);
                repaint();
                QCoreApplication::processEvents();

                pthread_attr_t attributes;
                pthread_attr_init(&attributes);
                pthread_attr_setstacksize(&attributes, 4 * 1024 * 1024);
                const int result = pthread_create(&thread, &attributes, pthreadTFDiskCopyAllFile, this);
                if (result)
                    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __func__ << "create pthread error";
                std::size_t stackSize;
                pthread_attr_getstacksize(&attributes, &stackSize);
                pthread_attr_destroy(&attributes);
                qDebug() << "../source/UI/showFileList.cpp" << __func__ << "pthread size: " << stackSize;
                pthread_detach(thread);
                return;
            }
            oneButtonDialogShow(tr("Insufficient RAM"), tr("Confirm"));
            goto resetCopyState;
        }
    }
    m_bSubDir = false;
    m_bPreBuildCopy = false;
    m_curPath = "";
    return;

resetCopyState:
    m_bSubDir = false;
    m_bPreBuildCopy = false;
    QString::fromAscii("").swap(m_curPath);
}





void ShowFileList::preBuildCopy(QString file)
{
    QObject::disconnect(PreBuild::instPreBuild, "2sig_print(QString,bool,int)", this, "1preBuildPrint(QString,bool,int)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_copy(QString)", this, "1preBuildCopy(QString)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_remove(QString)", this, "1preBuildRemove(QString)");
    m_bPreBuildCopy = true;
    m_selectedList.clear();
    m_selectedList.append(file);
    on_copyBtn_clicked();
}

// CONTEXT-ONLY (0x0006a374 _ZN12ShowFileList13preBuildPrintE7QStringbi)


void ShowFileList::preBuildPrint(QString fileName, bool flag, int type)
{
    m_flag3c = flag;
    disconnect(PreBuild::instPreBuild, SIGNAL(sig_print(QString,bool,int)), this, SLOT(preBuildPrint(QString,bool,int)));
    disconnect(PreBuild::instPreBuild, SIGNAL(sig_copy(QString)), this, SLOT(preBuildCopy(QString)));
    disconnect(PreBuild::instPreBuild, SIGNAL(sig_remove(QString)), this, SLOT(preBuildRemove(QString)));
    if (m_fromWhere == SHOW_FILES_USB) {
        m_bSubDir = true;
        m_bPreBuildCopy = true;
        m_printType = type;
        m_curPath = fileName;
        m_selectedList.clear();
        m_selectedList.append(fileName);
        on_copyBtn_clicked();
    } else {
        m_bSubDir = false;
        m_curPath = "";
        MainWindow::instMainWindow->showPrintWidget(fileName, m_flag3c, true, type);
    }
}

// CONTEXT-ONLY (0x0006a4a4 _ZN12ShowFileList8copyFailEv)


void ShowFileList::copyFail()
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bSubDir = false;
    m_bPreBuildCopy = false;
    m_curPath = "";
    sig_copyFail();
}

// CONTEXT-ONLY (0x0006a5ec _ZN12ShowFileList14copySuccessfulEv)


void ShowFileList::copySuccessful()
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bPreBuildCopy = false;
    sig_copySuccessful();
}

// COPY-ADDR: FIRMWAREEXE 0x0006a6fc
// COPY-SYM: _ZN12ShowFileList19slot_copySuccessfulEv


void ShowFileList::slot_copySuccessful()
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(false);
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
    m_bSelectMode = false;
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (m_bSubDir) {
        m_bSubDir = false;
        QString dst = QString("/data") + "/" + QFileInfo(m_curPath).fileName();
        qDebug() << "Print from USB name: " << dst;
        MainWindow::instMainWindow->showPrintWidget(dst, m_flag3c, true, m_printType);
    } else {
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_2, tr("Copied"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_2, tr("Copied"), tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        QCoreApplication::processEvents();
    }
    MainWindow::instMainWindow->mainUploadFileList();
    update();
}

// CONTEXT-ONLY (0x0006aa7c _ZN12ShowFileList11copyProcessEii)


void ShowFileList::copyProcess(int cur, int total)
{
    if (cur == total) {
        m_copyFinishSize += cur;
        if (ProgressDialog::instProgressDialog != 0) {
            ProgressDialog::instProgressDialog->setValue(m_copyFinishSize);
        }
        qDebug() << "../source/UI/showFileList.cpp" << "Copy file finish: " << m_copyFinishSize << " totalSize:" << m_copyTotalSize;
    } else {
        if (ProgressDialog::instProgressDialog != 0) {
            ProgressDialog::instProgressDialog->setValue(m_copyFinishSize + cur);
        }
    }
}

// CONTEXT-ONLY (0x0006ac68 _Z20CopyProgressCBResultii)


void CopyProgressCBResult(int a, int b)
{
    ShowFileList::instShowFileList->copyProcess(a, b);
}

// CONTEXT-ONLY (0x0006bd7c _Z17pthreadUncompressPv)


static bool isSystemDataPath(const QString &path)
{
    static const char *const protectList[] = {
        "/data/queue",
        "/data/3mf",
        "/data/camera",
        "/data/logFiles",
        "/data/uploadThumbnail",
        "/data/AppConfig"
    };
    for (size_t i = 0; i < sizeof(protectList) / sizeof(protectList[0]); ++i) {
        QString p = QString(protectList[i]);
        if (path == p || path.startsWith(p + "/")) {
            return true;
        }
    }
    return false;
}

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_rsi() { return __func__; }

// COPY-ADDR: FIRMWAREEXE 0x0006ac7c
// COPY-SYM: _ZN12ShowFileList16removeSelectItemERK7QString
int ShowFileList::removeSelectItem(const QString &path)
{
    if (path.isEmpty()) {
        qWarning() << __func__ << 1557 << "empty path, skip";
        return -1;
    }

    QString cleanPath = QDir::cleanPath(path);
    QString root = currentRootPath();
    if (!cleanPath.startsWith(root + "/")) {
        qWarning() << __func__ << 1564 << "path out of root, skip:" << cleanPath << "root:" << root;
        return -1;
    }

    if (m_fromWhere != SHOW_FILES_QUEUE && isSystemDataPath(cleanPath)) {
        qWarning() << __func__ << 1569 << "system path protected, skip:" << cleanPath;
        return -1;
    }

    QFileInfo fi(cleanPath);
    if (!fi.exists()) {
        qWarning() << __func__ << 1574 << "path not exist, skip:" << cleanPath;
        return -1;
    }

    int ret = -1;
    if (fi.isDir()) {
        ret = ffsdk::FileManager::removeDir(cleanPath.toStdString(), false);
        qDebug() << __func__ << 1581 << "removeDir:" << cleanPath << "ret:" << ret;
    } else {
        if (fi.suffix().toLower() == "3mf" && m_fromWhere != SHOW_FILES_QUEUE) {
            QString thumbDir = (m_fromWhere == SHOW_FILES_USB) ? QString("/data/3mf/usb/thum") : QString("/data/3mf/thum");
            QString thumbPath = thumbDir + "/" + fi.fileName() + ".png";
            ffsdk::FileManager::remove(thumbPath.toStdString());
        }
        ret = ffsdk::FileManager::remove(cleanPath.toStdString());
        qDebug() << __func__ << 1590 << "remove:" << cleanPath << "ret:" << ret;
    }
    if (ret == 0) {
        m_printedList.removeOne(cleanPath);
    }
    return ret;
}




void ShowFileList::startUncompress()
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __func__;
    const std::vector<ffsdk::FileInfo> queue = m_queue;
    for (std::size_t i = 0; i < queue.size(); ++i) {
        if (queue[i].type != ffsdk::TYPE_FILE) {
            continue;
        }
        const QString name = QString().fromStdString(ffsdk::FileManager::fileName(queue[i].name));
        if (QFileInfo(name).suffix() != "3mf") {
            continue;
        }

        QString thumbnail;
        if (m_fromWhere == SHOW_FILES_USB) {
            thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
        } else {
            thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
        }
        const QString tempPath("/data/3mf/temp");
        const bool thumbnailExists = QFile(thumbnail).exists();
        if (thumbnailExists) {
            continue;
        }
        if (ffsdk::Zip::uncompress(queue[i].name, tempPath.toStdString(), "") < 0) {
            continue;
        }

        QString thumbnailSource;

        QMap<int, MFConfig> configMap;
        read3mfConfig(tempPath + "/Metadata/model_settings.config", configMap);
        for (int index = 0; index < configMap.size(); ++index) {
            const MFConfig config = configMap.value(index);
            if (!config.s04.isEmpty() && !config.s08.isEmpty()) {
                thumbnailSource = QString("/data/3mf/temp") + "/" + config.s08;
                break;
            }
        }
        qDebug() << __func__ << "3mf copy thum src:" << thumbnailSource;
        qDebug() << __func__ << "3mf copy thum tar:" << thumbnail;
        {
            const std::string source = thumbnailSource.toStdString();
            const std::string destination = thumbnail.toStdString();
            ffsdk::FileManager::copy(source, destination, std::function<void(int, int)>());
        }
        sync();
        ffsdk::FileManager::removeDir(QString("/data/3mf/temp").toStdString(), true);
    }
    std::system("echo 3 > /proc/sys/vm/drop_caches");
}




void *pthreadUncompress(void *arg)
{
    ShowFileList *s = static_cast<ShowFileList *>(arg);
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__;
    s->startUncompress();
    s->endUncompress();
    return NULL;
}

// CONTEXT-ONLY (0x0006cb3c _ZN12ShowFileList17prepareShowWidgetEv)





// COPY-ADDR: FIRMWAREEXE 0x0006be8c
// COPY-SYM: _ZN12ShowFileList19showFileMsgToWidgetEv
void ShowFileList::showFileMsgToWidget()
{
    qDebug() << "../source/UI/showFileList.cpp" << __func__;
    QString name;
    QString caption;
    QString path;
    for (int index = 0; index < 6; ++index)
        m_printedBox[index]->hide();

    if (m_totalFiles < 6) {
        visibleBtn(false);
        for (int index = 0; index < 6; ++index)
            m_checkBox[index]->hide();
        for (size_t index = 0; index < m_queue.size(); ++index) {
            path = QString().fromStdString(m_queue[index].name);
            name = QString().fromStdString(ffsdk::FileManager::fileName(m_queue[index].name));
            if (m_queue[index].type == ffsdk::TYPE_FILE) {
                if (QFileInfo(name).suffix() == "3mf") {
                    QString thumbnail;
                    if (m_fromWhere == SHOW_FILES_USB)
                        thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
                    else
                        thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
                    m_clickBtns[index]->setIconSize(QSize(140, 111));
                    m_clickBtns[index]->setIcon(QIcon(thumbnail));
                } else {
                    QPixmap pixmap = readFileGetPixmap(path, 140, 110, true);
                    if (!pixmap.isNull()) {
                        m_clickBtns[index]->setIconSize(QSize(pixmap.width(), pixmap.height()));
                        m_clickBtns[index]->setIcon(QIcon(pixmap));
                    } else {
                        m_clickBtns[index]->setIconSize(QSize(140, 111));
                        m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                    }
                }
                if (m_bSelectMode) {
                    if (m_selectedList.indexOf(path) >= 0) {
                        qDebug() << "../source/UI/showFileList.cpp" << __func__ << 773;
                        m_checkBox[index]->setChecked(true);
                    } else {
                        m_checkBox[index]->setChecked(false);
                    }
                    m_checkBox[index]->show();
                }
            } else if (m_queue[index].type == ffsdk::TYPE_DIR) {
                m_clickBtns[index]->setIconSize(QSize(172, 112));
                m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "Folder.png"));
                refreshCheckBox(index, path);
            }

            QFontMetrics metrics(m_bgFrames[index]->font());
            caption = metrics.elidedText(name, Qt::ElideRight, m_bgFrames[index]->width());
            m_bgFrames[index]->setText(caption);
            m_bgFrames[index]->show();
            m_clickBtns[index]->show();
            m_printedList.contains(path);
        }
    } else {
        for (int index = 0; index < 6; ++index) {
            m_clickBtns[index]->show();
            m_bgFrames[index]->show();
            m_printedBox[index]->hide();
        }
        for (int index = 0; index < 6; ++index) {
            path = QString().fromStdString(m_queue[index].name);
            name = QString().fromStdString(ffsdk::FileManager::fileName(m_queue[index].name));
            if (m_queue[index].type == ffsdk::TYPE_FILE) {
                if (QFileInfo(name).suffix() == "3mf") {
                    QString thumbnail;
                    if (m_fromWhere == SHOW_FILES_USB)
                        thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
                    else
                        thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
                    m_clickBtns[index]->setIconSize(QSize(140, 111));
                    m_clickBtns[index]->setIcon(QIcon(thumbnail));
                } else {
                    QPixmap pixmap = readFileGetPixmap(path, 140, 110, true);
                    if (!pixmap.isNull()) {
                        m_clickBtns[index]->setIconSize(QSize(pixmap.width(), pixmap.height()));
                        m_clickBtns[index]->setIcon(QIcon(pixmap));
                    } else {
                        m_clickBtns[index]->setIconSize(QSize(140, 111));
                        m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                    }
                }
                if (m_bSelectMode) {
                    if (m_selectedList.indexOf(path) >= 0) {
                        m_checkBox[index]->setChecked(true);
                    } else {
                        m_checkBox[index]->setChecked(false);
                    }
                    m_checkBox[index]->show();
                }
            } else if (m_queue[index].type == ffsdk::TYPE_DIR) {
                m_clickBtns[index]->setIconSize(QSize(172, 112));
                m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "Folder.png"));
                refreshCheckBox(index, path);
            }

            QFontMetrics metrics(m_bgFrames[index]->font());
            caption = metrics.elidedText(name, Qt::ElideRight, m_bgFrames[index]->width());
            m_bgFrames[index]->setText(caption);
            m_bgFrames[index]->show();
            m_clickBtns[index]->show();
            m_printedList.contains(path);
        }
    }
}





void ShowFileList::prepareShowWidget()
{
    if (m_fromWhere == SHOW_FILES_QUEUE) {
        for (unsigned int i = 0; i < m_queue.size(); ++i) {
            if (m_printedList.contains(QString().fromStdString(m_queue[i].name))) {
                m_queueA.push_back(m_queue[i]);
            } else {
                m_queueB.push_back(m_queue[i]);
            }
        }
        m_queue.clear();
        for (unsigned int i = 0; i < m_queueB.size(); ++i) {
            m_queue.push_back(m_queueB[i]);
        }
    }
    ui->pageWidget->show();
    m_totalFiles = m_queue.size();
    m_totalPages = (m_totalFiles - 1) / 6 + 1;
    ui->label->setText("1/" + QString::number(m_totalPages));
    if (m_totalPages == 1) {
        ui->up->setEnabled(false);
        ui->down->setEnabled(false);
    } else {
        ui->up->setEnabled(false);
        ui->down->setEnabled(true);
    }
    showFileMsgToWidget();
    if (UncompressDialog::instUncompressDialog != 0) {
        UncompressDialog::instUncompressDialog->hide();
        UncompressDialog::instUncompressDialog->close();
        UncompressDialog::instUncompressDialog = 0;
    }
}

// COPY-ADDR: FIRMWAREEXE 0x0006de54
// COPY-SYM: _ZN12ShowFileList18initSearchFileListEv


struct compare_character_AZ { bool operator()(const ffsdk::FileInfo &left, const ffsdk::FileInfo &right) const { return QString::fromStdString(left.name).toLower() < QString::fromStdString(right.name).toLower(); } };

struct compare_character_time {
    bool operator()(const ffsdk::FileInfo &left, const ffsdk::FileInfo &right) const
    {
        return left.mtime < right.mtime;
    }
};

// COPY-ADDR: 0x0006cf30
void ShowFileList::getDiskFileList(QString path)
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __func__ << "search path" << path;
    visibleBtn(false);
    m_diskPath = path;
    std::vector<ffsdk::FileInfo> files;
    m_queue.clear();
    m_queueA.clear();
    m_queueB.clear();
    m_curPage = 0;
    m_needsThumbnail = false;

    std::vector<std::string> suffixes;
    suffixes.emplace_back(std::string(".g"));
    suffixes.emplace_back(std::string(".gx"));
    suffixes.emplace_back(std::string(".gcode"));
    suffixes.emplace_back(std::string(".3mf"));

    int result;
    if (path == "/data") {
        result = ffsdk::FileManager::entryList(files, path.toStdString(), false, true, true, "", suffixes);
    } else if (path == "/data/queue") {
        result = ffsdk::FileManager::entryList(files, path.toStdString(), false, true, true, "", suffixes);
    } else {
        result = ffsdk::FileManager::entryList(files, path.toStdString(), false, false, true, "", suffixes);
    }

    std::list<ffsdk::FileInfo> sorted;
    for (size_t index = 0; index < files.size(); ++index)
        sorted.push_back(files[index]);
    files.clear();
    if (m_sortType == 3) {
        sorted.sort(compare_character_time());
    } else if (m_sortType == 2) {
        sorted.sort(compare_character_time());
        sorted.reverse();
    } else if (m_sortType == 0) {
        sorted.sort(compare_character_AZ());
    } else if (m_sortType == 1) {
        sorted.sort(compare_character_AZ());
        sorted.reverse();
    }
    for (const ffsdk::FileInfo &entry : sorted) {
        files.push_back(entry);
        qDebug() << "sortTime:" << DatetimeToString(entry.mtime)
                 << " name:" << QString().fromStdString(entry.name);
    }
    sorted.clear();

    if (result) {
        qDebug() << "../source/UI/showFileList.cpp" << __func__ << "entrylist error";
        return;
    }

    for (size_t index = 0; index < files.size(); ++index) {
        if (files[index].type == ffsdk::TYPE_DIR)
            m_queue.push_back(files[index]);
    }
    for (size_t index = 0; index < files.size(); ++index) {
        if (files[index].type != ffsdk::TYPE_FILE)
            continue;

        m_queue.push_back(files[index]);
        const QString name = QString().fromStdString(ffsdk::FileManager::fileName(files[index].name));
        if (QFileInfo(name).suffix() == "3mf") {
            QString thumbnail;
            if (m_fromWhere == SHOW_FILES_USB)
                thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
            else
                thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";

            if (!QFile(thumbnail).exists())
                m_needsThumbnail = true;
        }
    }
    if (m_needsThumbnail) {
        startPthreadUncompress();
        return;
    }
    prepareShowWidget();
}




void ShowFileList::initSearchFileList()
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_sortType = 2;
    ui->back->setVisible(false);
    ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeD_c.png"));
    ui->listChara->setIcon(QIcon(ICON_PATH + "build/charA.png"));
    m_curPage = 0;
    m_totalPages = 0;
    m_totalFiles = 0;
    m_copyTotalSize = 0;
    m_copyFinishSize = 0;
    m_bSelectMode = false;
    m_bSelectAll = false;
    m_bUsbRemoving = false;
    m_flag31 = false;
    m_copyTasks.clear();
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
    m_bSelectMode = false;
    m_selectedList.clear();
    ui->up->setEnabled(false);
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setEnabled(false);
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(false);
    }
    if (m_fromWhere == SHOW_FILES_LOCAL) {
        m_diskPath = "/data";
        ui->listChara->setVisible(true);
        ui->listTime->setVisible(true);
    } else if (m_fromWhere == SHOW_FILES_USB) {
        m_diskPath = "/media";
        ui->listChara->setVisible(true);
        ui->listTime->setVisible(true);
    } else {
        m_diskPath = "/data";
        ui->listChara->setVisible(true);
        ui->listTime->setVisible(true);
    }
    getDiskFileList(m_diskPath);
}

// CONTEXT-ONLY (0x0006e174 _ZN12ShowFileList19initLocalFileWidgetEv)


void ShowFileList::initLocalFileWidget()
{
    ui->local->setStyleSheet("background-image: url(:/res/icon/build/local_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
    ui->usb->setStyleSheet("background-image: url(:/res/icon/build/usb.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
    m_fromWhere = SHOW_FILES_LOCAL;
    m_bSubDir = false;
    m_curPath = "";
    initSearchFileList();
}

// CONTEXT-ONLY (0x0006e24c _ZN12ShowFileListC1E18ShowFilesFromWhereP7QWidget)
ShowFileList::ShowFileList(ShowFilesFromWhere fromWhere, QWidget *parent)
    : QDialog(parent), m_fromWhere(fromWhere), ui(new Ui_ShowFileList)
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    m_bSubDir = false;
    m_needsThumbnail = false;
    m_bPreBuildCopy = false;
    m_bSelectAll = false;
    instShowFileList = this;
    m_curPath = "";
    m_flag3c = false;
    m_clickBtns[0] = ui->tbtn1;
    m_clickBtns[1] = ui->tbtn2;
    m_clickBtns[2] = ui->tbtn3;
    m_clickBtns[3] = ui->tbtn4;
    m_clickBtns[4] = ui->tbtn5;
    m_clickBtns[5] = ui->tbtn6;
    m_checkBox[0] = ui->box1;
    m_checkBox[1] = ui->box2;
    m_checkBox[2] = ui->box3;
    m_checkBox[3] = ui->box4;
    m_checkBox[4] = ui->box5;
    m_checkBox[5] = ui->box6;
    m_printedBox[0] = ui->printed1;
    m_printedBox[1] = ui->printed2;
    m_printedBox[2] = ui->printed3;
    m_printedBox[3] = ui->printed4;
    m_printedBox[4] = ui->printed5;
    m_printedBox[5] = ui->printed6;
    m_bgFrames[0] = ui->label1;
    m_bgFrames[1] = ui->label2;
    m_bgFrames[2] = ui->label3;
    m_bgFrames[3] = ui->label4;
    m_bgFrames[4] = ui->label5;
    m_bgFrames[5] = ui->label6;
    for (int i = 0; i < 6; ++i) {
        m_printedBox[i]->hide();
        m_clickBtns[i]->setIconSize(QSize(140, 110));
        m_clickBtns[i]->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        m_clickBtns[i]->setStyleSheet("background-color: #3E3E3E;border:0px ;font: 20px;border-top-right-radius:5px;border-top-left-radius:5px;border-bottom-right-radius:0px;border-bottom-left-radius:0px;");
        m_bgFrames[i]->setStyleSheet("border:0px solid;background-color: #3E3E3E;color:#FFFFFF;font:16px;border-bottom-right-radius:5px;border-bottom-left-radius:5px;border-top-right-radius:0px;border-top-left-radius:0px;");
        connect(m_clickBtns[i], SIGNAL(pressed()), this, SLOT(slot_click_btn_pressed()));
        connect(m_clickBtns[i], SIGNAL(released()), this, SLOT(slot_click_btn_released()));
        connect(m_clickBtns[i], SIGNAL(clicked()), this, SLOT(slot_click_btn_clicked()));
    }
    ui->groupBox->move(420, -2);
    ui->groupBox2->move(420, -2);
    ui->groupBox->show();
    ui->groupBox2->hide();
    ui->pageWidget->hide();
    connect(MainWindow::instMainWindow, SIGNAL(sig_usbUnmount()), this, SLOT(slot_usbRemove()));
    connect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
    connect(this, SIGNAL(sig_copyFail()), this, SLOT(slot_copyFail()));
    connect(this, SIGNAL(sig_endUncompress()), this, SLOT(doEndUncompress()));
    initLocalFileWidget();
}

// CONTEXT-ONLY (0x0006e698 _ZN12ShowFileList10delayCloseEv)


void ShowFileList::delayClose()
{
    initLocalFileWidget();
}

// CONTEXT-ONLY (0x0006e69c _ZN12ShowFileList16on_local_clickedEv)


void ShowFileList::on_local_clicked()
{
    initLocalFileWidget();
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
}

// CONTEXT-ONLY (0x0006e6c4 _ZN12ShowFileList17initUsbFileWidgetEv)


void ShowFileList::initUsbFileWidget()
{
    ui->local->setStyleSheet("background-image: url(:/res/icon/build/local.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
    ui->usb->setStyleSheet("background-image: url(:/res/icon/build/usb_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
    m_fromWhere = SHOW_FILES_USB;
    if (MainWindow::instMainWindow->m_bUsbExist) {
        m_bSubDir = false;
        m_curPath = "";
        ui->pageWidget->hide();
        initSearchFileList();
    } else {
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->hide();
        }
        visibleBtn(false);
        ui->pageWidget->hide();
    }
}

// CONTEXT-ONLY (0x0006e7d0 _ZN12ShowFileList18flashUDiskFileListEb)


void ShowFileList::flashUDiskFileList(bool)
{
    if (m_fromWhere == 0) {
        initUsbFileWidget();
    }
}

// CONTEXT-ONLY (0x0006e7dc _ZN12ShowFileList14on_usb_clickedEv)


void ShowFileList::on_usb_clicked()
{
    initUsbFileWidget();
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
}

// CONTEXT-ONLY (0x0006e804 _ZN12ShowFileList10initReviewE18ShowFilesFromWhere)


void ShowFileList::initReview(ShowFilesFromWhere fromWhere)
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    if (fromWhere == SHOW_FILES_QUEUE) {
        m_diskPath = "/data/queue";
        m_fromWhere = fromWhere;
        ui->listChara->hide();
        ui->listTime->hide();
        getDiskFileList(m_diskPath);
    }
}

// COPY-ADDR: FIRMWAREEXE 0x0006e98c
// COPY-SYM: _ZN12ShowFileList9resetViewEv


void ShowFileList::resetView()
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bSelectMode = false;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(false);
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
    if (m_fromWhere == SHOW_FILES_LOCAL) {
        m_diskPath = "/data";
    } else if (m_fromWhere == SHOW_FILES_QUEUE) {
        m_diskPath = "/data/queue";
    } else {
        m_diskPath = "/media";
    }
    getDiskFileList(m_diskPath);
}

// COPY-ADDR: FIRMWAREEXE 0x0006f078
// COPY-SYM: _ZN12ShowFileList15on_back_clickedEv


void ShowFileList::slot_click_btn_clicked()
{
    QObject *button = sender();
    int slot = 0;
    while (button != m_clickBtns[slot]) {
        if (++slot == 6)
            return;
    }

    qDebug() << "../source/UI/showFileList.cpp" << __func__;
    const int index = m_curPage * 6 + slot;
    if (index < 0 || static_cast<unsigned>(index) >= m_queue.size()) {
        qWarning() << __func__ << 362 << "index out of range, dex:" << index
                   << "size:" << static_cast<unsigned>(m_queue.size());
        return;
    }

    const QString path = QString().fromStdString(m_queue[index].name);
    if (Print::instPrint && MainWindow::instMainWindow->getPrintFileName() == path) {
        showFileBusyDialog();
        return;
    }

    const bool isDirectory = m_queue[index].type == ffsdk::TYPE_DIR;
    if (isDirectory) {
        if (m_bSelectMode) {
            if (m_selectedList.indexOf(path) >= 0) {
                m_selectedList.removeOne(path);
                m_checkBox[slot]->setChecked(false);
                if (m_bSelectAll) {
                    m_bSelectAll = false;
                    ui->selectAllBtn->setStyleSheet(
                        "border:0px;background-image: url(:/res/icon/build/select.png);"
                        "background-repeat: no-repeat;background-position: center;");
                }
            } else {
                m_selectedList.append(path);
                m_checkBox[slot]->setChecked(true);
            }
        } else {
            getDiskFileList(path);
            ui->back->setVisible(true);
        }
    } else if (m_bSelectMode) {
        const QString selectedPath = QString().fromStdString(m_queue[index].name);
        if (m_selectedList.indexOf(selectedPath) >= 0) {
            m_selectedList.removeOne(selectedPath);
            m_checkBox[slot]->setChecked(false);
            if (m_bSelectAll) {
                m_bSelectAll = false;
                ui->selectAllBtn->setStyleSheet(
                    "border:0px;background-image: url(:/res/icon/build/select.png);"
                    "background-repeat: no-repeat;background-position: center;");
            }
        } else {
            m_selectedList.append(selectedPath);
            m_checkBox[slot]->setChecked(true);
        }
    } else if (!PreBuild::instPreBuild) {
        PreBuild::instPreBuild = new PreBuild(m_fromWhere, path, 0);
        connect(PreBuild::instPreBuild, SIGNAL(sig_print(QString,bool,int)), this, SLOT(preBuildPrint(QString,bool,int)));
        connect(PreBuild::instPreBuild, SIGNAL(sig_copy(QString)), this, SLOT(preBuildCopy(QString)));
        connect(PreBuild::instPreBuild, SIGNAL(sig_remove(QString)), this, SLOT(preBuildRemove(QString)));
        PreBuild::instPreBuild->setVisible(true);
    }
}





void ShowFileList::on_back_clicked()
{
    m_bSelectAll = false;
    if (m_bSelectMode && m_selectedList.isEmpty()) {
        m_bSelectMode = false;
        m_selectedList.clear();
        for (int i = 0; i < 6; ++i) m_checkBox[i]->setVisible(false);
        for (int i = 0; i < 6; ++i) m_checkBox[i]->setChecked(false);
        update();
        return;
    }
    if (m_bSelectMode && (m_diskPath == "/data" || m_diskPath.contains("/media"))) {
        m_bSelectMode = false;
        m_selectedList.clear();
        for (int i = 0; i < 6; ++i) m_checkBox[i]->setVisible(false);
        for (int i = 0; i < 6; ++i) m_checkBox[i]->setChecked(false);
        update();
        return;
    }
    if (m_diskPath == "/data" || m_diskPath == "/media") {
        ui->back->setVisible(false);
        return;
    } else {
        QDir dir(m_diskPath);
        dir.cdUp();
        m_diskPath = dir.absolutePath();
        qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__ << " search path: " << m_diskPath;
        getDiskFileList(m_diskPath);
        if (m_diskPath == "/data" || m_diskPath == "/media") {
            ui->back->setVisible(false);
        }
    }
}





void ShowFileList::refreshAfterDelete()
{
    QString root = currentRootPath();
    QString path = QDir::cleanPath(m_diskPath);
    int depth = 0;
    while (!path.isEmpty() && path != root && !QFileInfo(path).exists() && depth < 16) {
        QString parent = QFileInfo(path).absolutePath();
        if (parent.isEmpty() || parent == path) {
            break;
        }
        path = QDir::cleanPath(parent);
        ++depth;
    }
    if (path.isEmpty() || !QFileInfo(path).exists()) {
        path = root;
    }
    ui->back->setVisible(path != root);
    getDiskFileList(path);
}

// CONTEXT-ONLY (0x0006fbd4 _ZN12ShowFileList14preBuildRemoveE7QString)


void ShowFileList::on_deleteBtn_clicked()
{
    if (m_selectedList.isEmpty()) {
        oneButtonDialogShow(tr("Not select file."), tr("Confirm"));
        return;
    }
    if (SelectDialog::instSelectDialog) {
        SelectDialog::instSelectDialog->close();
        SelectDialog::instSelectDialog = 0;
    }

    bool includesDirectory = false;
    for (int i = 0; i < m_selectedList.size(); ++i) {
        if (QFileInfo(m_selectedList.at(i)).isDir()) {
            includesDirectory = true;
            break;
        }
    }
    const QString message = includesDirectory ? tr("Delete folder and all files in it ?")
                                             : tr("Delete file ?");
    SelectDialog::instSelectDialog = new SelectDialog(ICON_TYPE_1, message, tr("Yes"), tr("No"), nullptr);
    const bool accepted = SelectDialog::instSelectDialog->exec() == QDialog::Accepted;
    if (accepted) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Waiting..."), 0);
        WaitMovieDialog::instWaitMovieDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        for (int i = 0; i < m_selectedList.size(); ++i) {
            qDebug() << __func__ << 1648 << "delete select file:" << m_selectedList.at(i);
            if (__builtin_expect(m_fromWhere == SHOW_FILES_USB, 1) && !MainWindow::instMainWindow->m_bUsbExist)
                break;
            const int result = removeSelectItem(m_selectedList.at(i));
            if (result)
                qCritical() << __func__ << 1655 << "delete [Error]:" << m_selectedList.at(i) << "ret:" << result;
        }
        sync();
        WaitMovieDialog::instWaitMovieDialog->close();
        m_bSelectMode = false;
        m_bSelectAll = false;
        m_selectedList.clear();
        for (int slot = 0; slot < 6; ++slot)
            m_checkBox[slot]->setVisible(false);
        for (int slot = 0; slot < 6; ++slot)
            m_checkBox[slot]->setChecked(false);
        ui->groupBox->setVisible(true);
        ui->groupBox2->setVisible(false);
        ui->selectAllBtn->setStyleSheet(
            "border:0px;background-image: url(:/res/icon/build/select.png);"
            "background-repeat: no-repeat;background-position: center;");
        refreshAfterDelete();
    } else {
        m_bSelectMode = false;
        m_selectedList.clear();
        for (int slot = 0; slot < 6; ++slot)
            m_checkBox[slot]->setVisible(false);
        for (int slot = 0; slot < 6; ++slot)
            m_checkBox[slot]->setChecked(false);
        ui->groupBox->setVisible(true);
        ui->groupBox2->setVisible(false);
    }
    MainWindow::instMainWindow->mainUploadFileList();
    update();
}





void ShowFileList::preBuildRemove(QString file)
{
    QObject::disconnect(PreBuild::instPreBuild, "2sig_print(QString,bool,int)", this, "1preBuildPrint(QString,bool,int)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_copy(QString)", this, "1preBuildCopy(QString)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_remove(QString)", this, "1preBuildRemove(QString)");
    m_selectedList.clear();
    m_selectedList.append(file);
    on_deleteBtn_clicked();
}

// CONTEXT-ONLY (0x0006fc48 _ZN12ShowFileList19on_listTime_clickedEv)


void ShowFileList::on_listTime_clicked()
{
    if (m_sortType == 2)
        m_sortType = 3;
    else
        m_sortType = 2;
    ui->listChara->setIcon(QIcon(ICON_PATH + "build/charD.png"));
    getDiskFileList(m_diskPath);
    update();
}

// CONTEXT-ONLY (0x0006fd5c _ZN12ShowFileList20on_listChara_clickedEv)


void ShowFileList::on_listChara_clicked()
{
    if (m_sortType == 0)
        m_sortType = 1;
    else
        m_sortType = 0;
    ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeA.png"));
    getDiskFileList(m_diskPath);
    update();
}

// CONTEXT-ONLY (0x0006fe74 _ZN12ShowFileList15doEndUncompressEv)


void ShowFileList::doEndUncompress()
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __FUNCTION__;
    prepareShowWidget();
}

// CONTEXT-ONLY (0x0007155c _ZN12ShowFileList6getMd5E7QString)


void ShowFileList::on_down_pressed()
{
    QString name;
    QString caption;
    QString path;
    if (m_totalFiles < 6)
        return;

    ++m_curPage;
    ui->up->setEnabled(true);
    if (m_curPage == m_totalPages)
        ui->down->setEnabled(false);

    const int page = m_curPage;
    const int start = page * 6;
    if (start >= m_totalFiles) {
        m_curPage = page - 1;
        return;
    }
    if (page + 1 == m_totalPages)
        ui->down->setEnabled(false);

    ui->label->setText(QString().number(m_curPage + 1) + "/" +
                           QString().number(m_totalPages));
    qDebug() << "../source/UI/showFileList.cpp" << 875 << "number:" << start
             << "vetor_size:" << m_totalFiles;
    for (int index = 0; index < 6; ++index)
        m_printedBox[index]->hide();

    if (start + 5 >= m_totalFiles) {
        ui->down->setEnabled(false);
        const int remaining = m_totalFiles - start;
        for (int index = 0; index < 6; ++index) {
            m_clickBtns[index]->hide();
            m_bgFrames[index]->hide();
            m_checkBox[index]->hide();
            m_checkBox[index]->setChecked(false);
        }
        for (int index = 0, fileIndex = start; index < remaining; ++index, ++fileIndex) {
            path = QString().fromStdString(m_queue[fileIndex].name);
            name = QString().fromStdString(ffsdk::FileManager::fileName(m_queue[fileIndex].name));
            if (m_queue[fileIndex].type == ffsdk::TYPE_FILE) {
                if (QFileInfo(name).suffix() == "3mf") {
                    QString thumbnail;
                    if (m_fromWhere == SHOW_FILES_USB)
                        thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
                    else
                        thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
                    m_clickBtns[index]->setIconSize(QSize(140, 111));
                    m_clickBtns[index]->setIcon(QIcon(thumbnail));
                } else {
                    QPixmap pixmap = readFileGetPixmap(path, 140, 110, true);
                    if (!pixmap.isNull()) {
                        m_clickBtns[index]->setIconSize(QSize(pixmap.width(), pixmap.height()));
                        m_clickBtns[index]->setIcon(QIcon(pixmap));
                    } else {
                        m_clickBtns[index]->setIconSize(QSize(140, 111));
                        m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                    }
                }
                if (m_bSelectMode) {
                    if (m_selectedList.indexOf(path) >= 0)
                        m_checkBox[index]->setChecked(true);
                    m_checkBox[index]->show();
                }
            } else if (m_queue[fileIndex].type == ffsdk::TYPE_DIR) {
                m_clickBtns[index]->setIconSize(QSize(172, 112));
                m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "Folder.png"));
                refreshCheckBox(index, path);
            }

            QFontMetrics metrics(m_bgFrames[index]->font());
            caption = metrics.elidedText(name, Qt::ElideRight, m_bgFrames[index]->width());
            m_bgFrames[index]->setText(caption);
            m_bgFrames[index]->show();
            m_clickBtns[index]->show();
            m_printedList.contains(path);
        }
    } else {
        if (m_bSelectMode) {
            for (int index = 0; index < 6; ++index)
                m_checkBox[index]->setChecked(false);
        }
        qDebug() << "../source/UI/showFileList.cpp" << 940;
        for (int index = 0, fileIndex = start; index < 6; ++index, ++fileIndex) {
            path = QString().fromStdString(m_queue[fileIndex].name);
            name = QString().fromStdString(ffsdk::FileManager::fileName(m_queue[fileIndex].name));
            if (m_queue[fileIndex].type == ffsdk::TYPE_FILE) {
                if (QFileInfo(name).suffix() == "3mf") {
                    QString thumbnail;
                    if (m_fromWhere == SHOW_FILES_USB)
                        thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
                    else
                        thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
                    m_clickBtns[index]->setIconSize(QSize(140, 111));
                    m_clickBtns[index]->setIcon(QIcon(thumbnail));
                } else {
                    QPixmap pixmap = readFileGetPixmap(path, 140, 110, true);
                    if (!pixmap.isNull()) {
                        m_clickBtns[index]->setIconSize(QSize(pixmap.width(), pixmap.height()));
                        m_clickBtns[index]->setIcon(QIcon(pixmap));
                    } else {
                        m_clickBtns[index]->setIconSize(QSize(140, 111));
                        m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                    }
                }
                if (m_bSelectMode) {
                    if (m_selectedList.indexOf(path) >= 0)
                        m_checkBox[index]->setChecked(true);
                    m_checkBox[index]->show();
                }
            } else if (m_queue[fileIndex].type == ffsdk::TYPE_DIR) {
                m_clickBtns[index]->setIconSize(QSize(172, 112));
                m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "Folder.png"));
                refreshCheckBox(index, path);
            }

            QFontMetrics metrics(m_bgFrames[index]->font());
            caption = metrics.elidedText(name, Qt::ElideRight, m_bgFrames[index]->width());
            m_bgFrames[index]->setText(caption);
            m_bgFrames[index]->show();
            m_clickBtns[index]->show();
            m_printedList.contains(path);
        }
    }
}





// COPY-ADDR: FIRMWAREEXE 0x00070ddc
// COPY-SYM: _ZN12ShowFileList13on_up_pressedEv
void ShowFileList::on_up_pressed()
{
    QString name;
    QString caption;
    QString path;
    ui->down->setEnabled(true);
    if (m_totalFiles < 6 || m_curPage == 0)
        return;

    for (int index = 0; index < 6; ++index)
        m_printedBox[index]->hide();

    --m_curPage;
    if (m_curPage == 0)
        ui->up->setEnabled(false);
    int fileIndex = m_curPage * 6;
    ui->label->setText(QString().number(m_curPage + 1) + "/" +
                           QString().number(m_totalPages));

    if (m_bSelectMode) {
        for (int index = 0; index < 6; ++index)
            m_checkBox[index]->setChecked(false);
    }

    for (int index = 0; index < 6; ++index) {
        path = QString().fromStdString(m_queue[fileIndex].name);
        name = QString().fromStdString(ffsdk::FileManager::fileName(m_queue[fileIndex].name));
        if (m_queue[fileIndex].type == ffsdk::TYPE_FILE) {
            if (QFileInfo(name).suffix() == "3mf") {
                QString thumbnail;
                if (m_fromWhere == SHOW_FILES_USB)
                    thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
                else
                    thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
                m_clickBtns[index]->setIconSize(QSize(140, 111));
                m_clickBtns[index]->setIcon(QIcon(thumbnail));
            } else {
                QPixmap pixmap = readFileGetPixmap(path, 140, 110, true);
                if (!pixmap.isNull()) {
                    m_clickBtns[index]->setIconSize(QSize(pixmap.width(), pixmap.height()));
                    m_clickBtns[index]->setIcon(QIcon(pixmap));
                } else {
                    m_clickBtns[index]->setIconSize(QSize(140, 111));
                    m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                }
            }
            if (m_bSelectMode) {
                if (m_selectedList.indexOf(path) >= 0)
                    m_checkBox[index]->setChecked(true);
                m_checkBox[index]->show();
            }
        } else if (m_queue[fileIndex].type == ffsdk::TYPE_DIR) {
            m_clickBtns[index]->setIconSize(QSize(172, 112));
            m_clickBtns[index]->setIcon(QIcon(ICON_PATH + "Folder.png"));
            refreshCheckBox(index, path);
        }

        QFontMetrics metrics(m_bgFrames[index]->font());
        caption = metrics.elidedText(name, Qt::ElideRight, m_bgFrames[index]->width());
        m_bgFrames[index]->setText(caption);
        m_bgFrames[index]->show();
        m_clickBtns[index]->show();
        m_printedList.contains(path);
        ++fileIndex;
    }
}





QString ShowFileList::getMd5(QString filePath)
{
    QFile file(filePath);
    QCryptographicHash md5(QCryptographicHash::Md5);
    file.open(QIODevice::ReadOnly);
    QByteArray ba;
    md5.reset();
    do {
        md5.addData(file.read(4096));
        if (file.error() > 0) {
            qWarning() << "../source/UI/showFileList.cpp" << __FUNCTION__ << "read dst file error:" << file.error();
            return "";
        }
    } while (!file.atEnd());
    ba = md5.result();
    file.close();
    QString res(ba.toHex().constData());
    return res;
}



// ADDRESS: FIRMWAREEXE 0x00071788
// SYMBOL: _Z24pthreadTFDiskCopyAllFilePv
// DEMANGLED: pthreadTFDiskCopyAllFile(void*)
void *pthreadTFDiskCopyAllFile(void *arg)
{
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __func__;
    ShowFileList *self = static_cast<ShowFileList *>(arg);
    QList<QPair<QString, QString>> tasks = self->m_copyTasks;
    self->m_bUsbRemoving = true;
    QFile file;
    bool isFail = false;
    for (int i = 0; i < tasks.size(); ++i) {
        if (!MainWindow::instMainWindow->m_bUsbExist) {
            self->copyFail();
            qCritical() << "copy fail , usb remove";
            isFail = true;
            break;
        }
        QString srcPath = tasks.at(i).first;
        QString dstPath = tasks.at(i).second;
        if (srcPath.isEmpty() || dstPath.isEmpty()) {
            qCritical() << __func__ << 1296 << "empty task, skip:" << i;
            continue;
        }
        qDebug() << "ffsdk::FileManager::copy start targetPath:" << dstPath;
        for (int retry = 0; retry < 3; ++retry) {
            if (ffsdk::FileManager::exists(dstPath.toStdString())) {
                ffsdk::FileManager::remove(dstPath.toStdString());
                sync();
            }
            int ret = ffsdk::FileManager::copy(srcPath.toStdString(), dstPath.toStdString(), std::bind(CopyProgressCBResult, std::placeholders::_1, std::placeholders::_2));
            if (ret == 0) {
            qDebug() << "copy file finished.";
            QString srcMd5 = self->getMd5(srcPath);
            QString dstMd5 = self->getMd5(dstPath);
            qDebug() << __func__ << "srcFileMd5Str=" << srcMd5;
            qDebug() << __func__ << "dstFileMd5Str=" << dstMd5;
            if (srcMd5 != dstMd5 || srcMd5 == "" || dstMd5 == "") {
                if (ffsdk::FileManager::exists(dstPath.toStdString())) {
                    ffsdk::FileManager::remove(dstPath.toStdString());
                    sync();
                }
                sync();
                if (retry == 2) {
                    qDebug() << "copy file fail, md5 not same";
                    isFail = true;
                    break;
                }
            } else {
                if (QFileInfo(srcPath).suffix() == "3mf") {
                    QString thumSrc;
                    QString thumDst;
                    if (self->m_fromWhere == 1) {
                        thumSrc = QString("/data/3mf/thum") + "/" + QFileInfo(srcPath).fileName() + ".png";
                        thumDst = QString("/data/3mf/usb/thum") + "/" + QFileInfo(srcPath).fileName() + ".png";
                    } else if (self->m_fromWhere == 0) {
                        thumSrc = QString("/data/3mf/usb/thum") + "/" + QFileInfo(srcPath).fileName() + ".png";
                        thumDst = QString("/data/3mf/thum") + "/" + QFileInfo(srcPath).fileName() + ".png";
                    }
                    int thumRetry = 3;
                    while (thumRetry > 0) {
                        if (ffsdk::FileManager::copy(thumSrc.toStdString(), thumDst.toStdString(), std::function<void(int, int)>()) >= 0) {
                            break;
                        }
                        --thumRetry;
                    }
                }
                if (self->m_fromWhere == 0) {
                    getConfigFile()->configFile()->updateFileModifyTime(dstPath.toStdString());
                }
                break;
            }
            } else {
                if (retry == 2) {
                    qDebug() << "copy file fail, copy error";
                    isFail = true;
                    break;
                }
            }
        }
        if (isFail) {
            self->copyFail();
            break;
        }
    }
    sync();
    QDebug(QtCriticalMsg) << "../source/UI/showFileList.cpp" << __func__ << "g_isFail : " << isFail;
    sleep(2);
    if (!MainWindow::instMainWindow->m_bUsbExist) {
        self->copyFail();
        qCritical() << "copy fail , usb remove";
    } else if (Q_LIKELY(!isFail)) {
        self->copySuccessful();
    }
    self->m_bUsbRemoving = false;
    self->m_flag31 = false;
    qCritical() << "..................copy progress finished...............";
    return 0;
}




void Ui_ShowFileList::retranslateUi(QDialog *ShowFileList) {
    ShowFileList->setWindowTitle(QApplication::translate("ShowFileList", "Dialog", 0, QApplication::UnicodeUTF8));
    label2->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    box2->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    tbtn2->setText(QString());
    box5->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    back->setText(QString());
    tbtn3->setText(QString());
    tbtn4->setText(QString());
    tbtn5->setText(QString());
    printed2->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    label3->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    label6->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    box3->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    printed4->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    tbtn1->setText(QString());
    printed3->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    box6->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    label4->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    label5->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    printed6->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    label1->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    box1->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    box4->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    tbtn6->setText(QString());
    printed1->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    printed5->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    label->setText(QApplication::translate("ShowFileList", "1 / 2", 0, QApplication::UnicodeUTF8));
    up->setText(QString());
    down->setText(QString());
    groupBox->setTitle(QString());
    select->setText(QString());
    listChara->setText(QApplication::translate("ShowFileList", "Chara", 0, QApplication::UnicodeUTF8));
    listTime->setText(QApplication::translate("ShowFileList", "Time", 0, QApplication::UnicodeUTF8));
    groupBox2->setTitle(QString());
    selectCancel->setText(QString());
    deleteBtn->setText(QString());
    copyBtn->setText(QString());
    selectAllBtn->setText(QString());
    local->setText(QString());
    usb->setText(QString());
}


// COPY-ADDR: FIRMWAREEXE 0x00072d24
// COPY-SYM: _ZN15Ui_ShowFileList7setupUiEP7QDialog
void Ui_ShowFileList::setupUi(QDialog *ShowFileList) {
    if (ShowFileList->objectName().isEmpty())
        ShowFileList->setObjectName(QString::fromUtf8("ShowFileList"));
    ShowFileList->resize(714, 425);
    ShowFileList->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
    widget = new QWidget(ShowFileList);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(2, 60, 701, 360));
    widget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-bottom-right-radius:10px;\nborder-bottom-left-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:10px;"));
    widgetFile = new QWidget(widget);
    widgetFile->setObjectName(QString::fromUtf8("widgetFile"));
    widgetFile->setGeometry(QRect(2, 30, 691, 321));
    widgetFile->setStyleSheet(QString::fromUtf8("border:0px;"));
    label2 = new QLabel(widgetFile);
    label2->setObjectName(QString::fromUtf8("label2"));
    label2->setGeometry(QRect(200, 120, 150, 31));
    label2->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label2->setAlignment(Qt::AlignCenter);
    box2 = new QCheckBox(widgetFile);
    box2->setObjectName(QString::fromUtf8("box2"));
    box2->setGeometry(QRect(202, 3, 28, 28));
    box2->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box2->setChecked(true);
    tbtn2 = new QToolButton(widgetFile);
    tbtn2->setObjectName(QString::fromUtf8("tbtn2"));
    tbtn2->setGeometry(QRect(200, 0, 150, 120));
    tbtn2->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    box5 = new QCheckBox(widgetFile);
    box5->setObjectName(QString::fromUtf8("box5"));
    box5->setGeometry(QRect(202, 173, 28, 28));
    box5->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box5->setChecked(true);
    back = new QToolButton(widgetFile);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(585, 248, 91, 61));
    back->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/build/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(72, 72));
    tbtn3 = new QToolButton(widgetFile);
    tbtn3->setObjectName(QString::fromUtf8("tbtn3"));
    tbtn3->setGeometry(QRect(380, 0, 150, 120));
    tbtn3->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    tbtn4 = new QToolButton(widgetFile);
    tbtn4->setObjectName(QString::fromUtf8("tbtn4"));
    tbtn4->setGeometry(QRect(20, 170, 150, 120));
    tbtn4->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    tbtn5 = new QToolButton(widgetFile);
    tbtn5->setObjectName(QString::fromUtf8("tbtn5"));
    tbtn5->setGeometry(QRect(200, 170, 150, 120));
    tbtn5->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    printed2 = new QCheckBox(widgetFile);
    printed2->setObjectName(QString::fromUtf8("printed2"));
    printed2->setGeometry(QRect(320, 4, 26, 22));
    printed2->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    label3 = new QLabel(widgetFile);
    label3->setObjectName(QString::fromUtf8("label3"));
    label3->setGeometry(QRect(380, 120, 150, 31));
    label3->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label3->setAlignment(Qt::AlignCenter);
    label6 = new QLabel(widgetFile);
    label6->setObjectName(QString::fromUtf8("label6"));
    label6->setGeometry(QRect(380, 290, 150, 31));
    label6->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label6->setAlignment(Qt::AlignCenter);
    box3 = new QCheckBox(widgetFile);
    box3->setObjectName(QString::fromUtf8("box3"));
    box3->setGeometry(QRect(382, 3, 28, 28));
    box3->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box3->setChecked(true);
    printed4 = new QCheckBox(widgetFile);
    printed4->setObjectName(QString::fromUtf8("printed4"));
    printed4->setGeometry(QRect(142, 173, 26, 22));
    printed4->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    tbtn1 = new QToolButton(widgetFile);
    tbtn1->setObjectName(QString::fromUtf8("tbtn1"));
    tbtn1->setGeometry(QRect(20, 0, 150, 120));
    tbtn1->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    printed3 = new QCheckBox(widgetFile);
    printed3->setObjectName(QString::fromUtf8("printed3"));
    printed3->setGeometry(QRect(501, 3, 26, 22));
    printed3->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    box6 = new QCheckBox(widgetFile);
    box6->setObjectName(QString::fromUtf8("box6"));
    box6->setGeometry(QRect(382, 173, 28, 28));
    box6->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box6->setChecked(true);
    label4 = new QLabel(widgetFile);
    label4->setObjectName(QString::fromUtf8("label4"));
    label4->setGeometry(QRect(20, 290, 150, 31));
    label4->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label4->setAlignment(Qt::AlignCenter);
    label5 = new QLabel(widgetFile);
    label5->setObjectName(QString::fromUtf8("label5"));
    label5->setGeometry(QRect(200, 290, 150, 31));
    label5->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label5->setAlignment(Qt::AlignCenter);
    printed6 = new QCheckBox(widgetFile);
    printed6->setObjectName(QString::fromUtf8("printed6"));
    printed6->setGeometry(QRect(500, 174, 26, 22));
    printed6->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    label1 = new QLabel(widgetFile);
    label1->setObjectName(QString::fromUtf8("label1"));
    label1->setGeometry(QRect(20, 120, 150, 31));
    label1->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label1->setAlignment(Qt::AlignCenter);
    box1 = new QCheckBox(widgetFile);
    box1->setObjectName(QString::fromUtf8("box1"));
    box1->setGeometry(QRect(22, 3, 28, 28));
    box1->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);\n}  \n\n\n"));
    box1->setChecked(true);
    box4 = new QCheckBox(widgetFile);
    box4->setObjectName(QString::fromUtf8("box4"));
    box4->setGeometry(QRect(22, 173, 28, 28));
    box4->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box4->setChecked(true);
    tbtn6 = new QToolButton(widgetFile);
    tbtn6->setObjectName(QString::fromUtf8("tbtn6"));
    tbtn6->setGeometry(QRect(380, 170, 150, 120));
    tbtn6->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    printed1 = new QCheckBox(widgetFile);
    printed1->setObjectName(QString::fromUtf8("printed1"));
    printed1->setGeometry(QRect(140, 4, 26, 22));
    printed1->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    printed5 = new QCheckBox(widgetFile);
    printed5->setObjectName(QString::fromUtf8("printed5"));
    printed5->setGeometry(QRect(320, 174, 26, 22));
    printed5->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    pageWidget = new QWidget(widgetFile);
    pageWidget->setObjectName(QString::fromUtf8("pageWidget"));
    pageWidget->setGeometry(QRect(580, 2, 101, 311));
    pageWidget->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
    label = new QToolButton(pageWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(0, 92, 101, 51));
    label->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color: #3E3E3E;\nborder: 0px;\ncolor:#FFFFFF;\nfont:24px;\nfont-weight:bold;\n}\n"));
    label->setIconSize(QSize(60, 60));
    label->setToolButtonStyle(Qt::ToolButtonTextOnly);
    up = new QToolButton(pageWidget);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(10, 4, 80, 81));
    up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\n\tbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#3E3E3E;\nbackground-image: url(:/res/icon/build/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/previous.png);\n}"));
    up->setIconSize(QSize(60, 60));
    up->setToolButtonStyle(Qt::ToolButtonIconOnly);
    down = new QToolButton(pageWidget);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(11, 136, 80, 81));
    down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\n\tbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/next.png);\n}\n"));
    down->setIconSize(QSize(60, 60));
    down->setToolButtonStyle(Qt::ToolButtonIconOnly);
    label2->raise();
    tbtn2->raise();
    tbtn3->raise();
    tbtn4->raise();
    tbtn5->raise();
    printed2->raise();
    label3->raise();
    label6->raise();
    box3->raise();
    printed4->raise();
    tbtn1->raise();
    printed3->raise();
    label4->raise();
    label5->raise();
    label1->raise();
    box1->raise();
    box4->raise();
    tbtn6->raise();
    printed1->raise();
    printed5->raise();
    printed6->raise();
    box2->raise();
    box5->raise();
    box6->raise();
    pageWidget->raise();
    back->raise();
    groupBox = new QGroupBox(ShowFileList);
    groupBox->setObjectName(QString::fromUtf8("groupBox"));
    groupBox->setGeometry(QRect(410, -2, 290, 60));
    groupBox->setStyleSheet(QString::fromUtf8("font:20px;color:#FFFFFF;border:0px;\nbackground-color:#3E3E3E"));
    groupBox->setAlignment(Qt::AlignCenter);
    select = new QToolButton(groupBox);
    select->setObjectName(QString::fromUtf8("select"));
    select->setGeometry(QRect(230, 0, 60, 60));
    select->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/List_edit.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/List_edit_c.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    listChara = new QToolButton(groupBox);
    listChara->setObjectName(QString::fromUtf8("listChara"));
    listChara->setGeometry(QRect(90, 0, 60, 60));
    listChara->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder:0px;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/build/charA.png"), QSize(), QIcon::Normal, QIcon::Off);
    listChara->setIcon(icon1);
    listChara->setIconSize(QSize(68, 68));
    listTime = new QToolButton(groupBox);
    listTime->setObjectName(QString::fromUtf8("listTime"));
    listTime->setGeometry(QRect(160, 0, 60, 60));
    listTime->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder:0px;"));
    QIcon icon2;
    icon2.addFile(QString::fromUtf8(":/res/icon/build/timeD.png"), QSize(), QIcon::Normal, QIcon::Off);
    listTime->setIcon(icon2);
    listTime->setIconSize(QSize(68, 68));
    listChara->raise();
    listTime->raise();
    select->raise();
    groupBox2 = new QGroupBox(ShowFileList);
    groupBox2->setObjectName(QString::fromUtf8("groupBox2"));
    groupBox2->setGeometry(QRect(410, -2, 290, 60));
    groupBox2->setStyleSheet(QString::fromUtf8("font:20px;\ncolor:#FFFFFF;\nborder:0px;\nbackground-color:#3E3E3E"));
    groupBox2->setAlignment(Qt::AlignCenter);
    selectCancel = new QToolButton(groupBox2);
    selectCancel->setObjectName(QString::fromUtf8("selectCancel"));
    selectCancel->setGeometry(QRect(230, 0, 60, 60));
    selectCancel->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/cancel.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/cancel.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    deleteBtn = new QToolButton(groupBox2);
    deleteBtn->setObjectName(QString::fromUtf8("deleteBtn"));
    deleteBtn->setGeometry(QRect(160, 0, 60, 60));
    deleteBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}"));
    copyBtn = new QToolButton(groupBox2);
    copyBtn->setObjectName(QString::fromUtf8("copyBtn"));
    copyBtn->setGeometry(QRect(90, 0, 60, 60));
    copyBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}"));
    selectAllBtn = new QToolButton(groupBox2);
    selectAllBtn->setObjectName(QString::fromUtf8("selectAllBtn"));
    selectAllBtn->setGeometry(QRect(20, 0, 60, 60));
    selectAllBtn->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/build/select.png);\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    widget_2 = new QWidget(ShowFileList);
    widget_2->setObjectName(QString::fromUtf8("widget_2"));
    widget_2->setGeometry(QRect(10, 0, 691, 60));
    widget_2->setStyleSheet(QString::fromUtf8("border-bottom:2px solid rgb(85, 87, 83);background-color:#3E3E3E"));
    local = new QToolButton(widget_2);
    local->setObjectName(QString::fromUtf8("local"));
    local->setGeometry(QRect(0, 0, 115, 60));
    local->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/build/local.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid rgb(85, 87, 83);\n"));
    usb = new QToolButton(widget_2);
    usb->setObjectName(QString::fromUtf8("usb"));
    usb->setGeometry(QRect(130, 0, 115, 60));
    usb->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/build/usb.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid rgb(85, 87, 83);\n}\nQToolButton:pressed\n{\nbackground-image: url(:/res/icon/filament/usb_c.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid #328DF8;\n}"));
    usb->raise();
    local->raise();
    widget->raise();
    widget_2->raise();
    groupBox2->raise();
    groupBox->raise();

    retranslateUi(ShowFileList);

    QMetaObject::connectSlotsByName(ShowFileList);
}

