#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <string>
#include <vector>
#include <iostream>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QCoreApplication>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QPair>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static const QString ICON_PATH = ":/res/icon/";

namespace ffsdk {
enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int remove(const std::string &path);
    static int removeDir(const std::string &path, bool keepRoot);
};
} // namespace ffsdk

enum ShowFilesFromWhere {
    SHOW_FILES_USB = 0,
    SHOW_FILES_LOCAL = 1,
    SHOW_FILES_QUEUE = 2
};

enum Icon_Type {
    ICON_TYPE_0 = 0,
    ICON_TYPE_1 = 1,
    ICON_TYPE_2 = 2
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui; // +0x14
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x1a9 - sizeof(QWidget)];
    bool m_bUsbExist; // +0x1a9

    void mainUploadFileList();
    void showPrintWidget(QString fileName, bool flag1, bool flag2, int type);
    QString getPrintFileName();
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
};

template <> void QList<QPair<QString, QString> >::clear();
template <> void QList<QString>::clear();

class ShowFileList : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ShowFileList *instShowFileList;

    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    ShowFileList(ShowFilesFromWhere fromWhere, QWidget *parent = 0);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~ShowFileList();

    QList<QString> m_selectedList;              // +0x14
    QList<QPair<QString, QString> > m_pairList; // +0x18
    QStringList m_printedList;                  // +0x1c
    std::vector<ffsdk::FileInfo> m_queue;       // +0x20
    ShowFilesFromWhere m_fromWhere;             // +0x2c
    bool m_bUsbRemoving;                        // +0x30
    bool m_flag31;                              // +0x31
    bool m_bSubDir;                             // +0x32
    bool m_bPreBuildCopy;                       // +0x33
    int m_printType;                            // +0x34
    QString m_curPath;                          // +0x38
    bool m_flag3c;                              // +0x3c
    bool m_flag3d;                              // +0x3d
    uint8_t pad_3e[2];                          // +0x3e
    Ui_ShowFileList *ui;                        // +0x40
    QToolButton *m_clickBtns[6];                // +0x44
    QLabel *m_bgFrames[6];                      // +0x5c
    QCheckBox *m_checkBox[6];                   // +0x74
    QCheckBox *m_printedBox[6];                 // +0x8c
    std::vector<ffsdk::FileInfo> m_queueA;      // +0xa4
    std::vector<ffsdk::FileInfo> m_queueB;      // +0xb0
    int m_sortType;                             // +0xbc
    QString m_diskPath;                         // +0xc0
    int m_totalFiles;                           // +0xc4
    int m_curPage;                              // +0xc8
    int m_totalPages;                           // +0xcc
    int m_copyTotalSize;                        // +0xd0
    int m_copyFinishSize;                       // +0xd4
    bool m_bSelectMode;                         // +0xd8
    bool m_bSelectAll;                          // +0xd9
    uint8_t pad_da[2];                          // +0xda

    void on_select_clicked();
    void slot_copySuccessful();
    void initSearchFileList();
    void getDiskFileList(QString path);
};

// UNPROMOTED: FIRMWAREEXE 0x000681e4
// UNPROMOTED_SYMBOL: _ZN12ShowFileList17on_select_clickedEv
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

// ADDRESS: FIRMWAREEXE 0x0006a6fc
// SYMBOL: _ZN12ShowFileList19slot_copySuccessfulEv
void ShowFileList::slot_copySuccessful()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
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

// UNPROMOTED: FIRMWAREEXE 0x0006de54
// UNPROMOTED_SYMBOL: _ZN12ShowFileList18initSearchFileListEv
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
    m_pairList.clear();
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
