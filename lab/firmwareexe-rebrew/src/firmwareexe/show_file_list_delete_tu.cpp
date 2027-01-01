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
    static int entryList(std::vector<FileInfo> &files, const std::string &path,
                         bool recursive, bool includeSpecial, bool sort,
                         const std::string &pattern, const std::vector<std::string> &suffixes);
};
}

enum ShowFilesFromWhere { SHOW_FILES_USB, SHOW_FILES_LOCAL, SHOW_FILES_QUEUE };
enum Icon_Type { ICON_TYPE_0, ICON_TYPE_1 };

long long check_free_space(const char *path);
void *pthreadTFDiskCopyAllFile(void *context);
QPixmap readFileGetPixmap(const QString &path, int width, int height, bool flag);

static const QString ICON_PATH = ":/res/icon/";

class SelectDialog : public QDialog {
    char pad[0x18 - sizeof(QDialog)];

public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    SelectDialog(Icon_Type icon, QString message, QString yes, QString no, QWidget *parent);
};

class WaitMovieDialog : public QDialog {
    char pad[0x28 - sizeof(QDialog)];

public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString message, QWidget *parent);
    void setLabelText(QString message);
};

class PreBuild : public QDialog {
    char pad[0x80 - sizeof(QDialog)];

public:
    static PreBuild *instPreBuild;
    PreBuild(ShowFilesFromWhere fromWhere, QString fileName, QWidget *parent);
};

class Print {
public:
    static Print *instPrint;
};

class MainWindow : public QWidget {
    char pad[0x1a9 - sizeof(QWidget)];

public:
    static MainWindow *instMainWindow;
    bool m_bUsbExist;
    QString getPrintFileName();
    void mainUploadFileList();
};

struct FileListClickUi {
    char pad00[0x18];
    QToolButton *back;
    char pad1c[0x54];
    QToolButton *pageLabel;
    QToolButton *up;
    QToolButton *down;
    QToolButton *select;
    char pad80[0x0c];
    QToolButton *selectCancel;
    char pad90[0x0c];
    QToolButton *selectAllBtn;
};

class ShowFileList : public QDialog {
    char pad00[0x14 - sizeof(QDialog)];
    QList<QString> m_selectedList;
    QList<QPair<QString, QString>> m_copyTasks;
    QStringList m_printedList;
    std::vector<ffsdk::FileInfo> m_queue;
    ShowFilesFromWhere m_fromWhere;
    char pad30[2];
    bool m_bSubDir;
    bool m_bPreBuildCopy;
    char pad34[4];
    QString m_curPath;
    bool m_flag3c;
    bool m_needsThumbnail;
    char pad3e[2];
    FileListClickUi *ui;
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
    void startPthreadUncompress();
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
};

// UNPROMOTED: FIRMWAREEXE 0x0006eb48
// UNPROMOTED_SYMBOL: _ZN12ShowFileList22slot_click_btn_clickedEv
void ShowFileList::slot_click_btn_clicked()
{
    QObject *button = sender();
    int slot = 0;
    while (slot < 6 && m_clickBtns[slot] != button)
        ++slot;
    if (slot == 6)
        return;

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

// UNPROMOTED: FIRMWAREEXE 0x0006f610
// UNPROMOTED_SYMBOL: _ZN12ShowFileList20on_deleteBtn_clickedEv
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
            if (m_fromWhere == SHOW_FILES_USB && !MainWindow::instMainWindow->m_bUsbExist)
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
        ui->select->setVisible(true);
        ui->selectCancel->setVisible(false);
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
        ui->select->setVisible(true);
        ui->selectCancel->setVisible(false);
    }
    MainWindow::instMainWindow->mainUploadFileList();
    update();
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
                    qCritical() << "../source/UI/showFileList.cpp" << __func__ << "create pthread error";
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
    ui->pageLabel->setText(QString().number(m_curPage + 1) + "/" +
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

    ui->pageLabel->setText(QString().number(m_curPage + 1) + "/" +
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

struct compare_character_AZ {
    bool operator()(const ffsdk::FileInfo &left, const ffsdk::FileInfo &right) const
    {
        return left.name < right.name;
    }
};

struct compare_character_time {
    bool operator()(const ffsdk::FileInfo &left, const ffsdk::FileInfo &right) const
    {
        return left.mtime < right.mtime;
    }
};

void ShowFileList::getDiskFileList(QString path)
{
    qCritical() << "../source/UI/showFileList.cpp" << __func__ << "search path" << path;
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
    switch (m_sortType) {
    case 0:
        sorted.sort(compare_character_AZ());
        break;
    case 1:
        sorted.sort(compare_character_AZ());
        sorted.reverse();
        break;
    case 2:
        sorted.sort(compare_character_time());
        sorted.reverse();
        break;
    case 3:
        sorted.sort(compare_character_time());
        break;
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
        const ffsdk::FileInfo &entry = files[index];
        if (entry.type != ffsdk::TYPE_FILE)
            continue;

        m_queue.push_back(entry);
        const QString name = QString().fromStdString(ffsdk::FileManager::fileName(entry.name));
        if (QFileInfo(name).suffix() == "3mf") {
            QString thumbnail;
            if (m_fromWhere == SHOW_FILES_USB)
                thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
            else
                thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";

            QFile cache(thumbnail);
            if (!cache.exists())
                m_needsThumbnail = true;
        }
    }
    if (m_needsThumbnail)
        startPthreadUncompress();
    else
        prepareShowWidget();
}
