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
    void startPthreadUncompress();
    void startUncompress();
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
};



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
            {
                const QString prefix = dstDir + "/";
                const QString name = fi.fileName();
                QString dstPath = prefix;
                dstPath.append(name);
                m_copyTasks.append(qMakePair(src, dstPath));
            }
            totalBytes += fi.size();
        } else {
            std::vector<ffsdk::FileInfo> children;
            if (ffsdk::FileManager::entryList(children, src.toStdString(), false, false, false, "", suffixs) != 0) {
                qCritical() << __FUNCTION__ << 1171 << "entryList fail:" << src;
                return -1;
            }
            for (size_t i = 0; i < children.size(); ++i) {
                const QString childPath = QString().fromStdString(children[i].name);
                queue.append(qMakePair(childPath, dstDir));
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

// ADDRESS: FIRMWAREEXE 0x0006ac7c
// SYMBOL: _ZN12ShowFileList16removeSelectItemERK7QString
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
    qCritical() << "../source/UI/showFileList.cpp" << __func__;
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
        if (m_fromWhere != SHOW_FILES_USB) {
            thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
        } else {
            thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
        }
        const QString tempPath("/data/3mf/temp");
        QString thumbnailSource;
        const bool thumbnailExists = QFile(thumbnail).exists();
        if (thumbnailExists) {
            continue;
        }
        if (ffsdk::Zip::uncompress(queue[i].name, tempPath.toStdString(), "") < 0) {
            continue;
        }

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



void ShowFileList::on_back_clicked()
{
    m_bSelectAll = false;
    if (m_bSelectMode) {
        if (m_selectedList.isEmpty()) {
            m_bSelectMode = false;
            m_selectedList.clear();
            for (QCheckBox *checkBox : m_checkBox) {
                checkBox->setVisible(false);
            }
            QCheckBox **box = m_checkBox;
            QCheckBox **end = m_checkBox + 6;
            while (box != end) {
                (*box++)->setChecked(false);
                if (box == end) {
                    break;
                }
                (*box++)->setChecked(false);
            }
            update();
            return;
        }
        if (m_diskPath == "/data" || m_diskPath.contains("/media")) {
            m_bSelectMode = false;
            m_selectedList.clear();
            for (int i = 0; i < 6; ++i) {
                m_checkBox[i]->setVisible(false);
            }
            for (int i = 0; i < 6; ++i) {
                m_checkBox[i]->setChecked(false);
            }
            update();
            return;
        }
    }
    if (m_diskPath == "/data" || m_diskPath == "/media") {
        ui->back->setVisible(false);
        return;
    }
    QDir dir(m_diskPath);
    dir.cdUp();
    dir.absolutePath().swap(m_diskPath);
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__ << " search path: " << m_diskPath;
    getDiskFileList(m_diskPath);
    if (m_diskPath == "/data" || m_diskPath == "/media") {
        ui->back->setVisible(false);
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



void *pthreadTFDiskCopyAllFile(void *arg)
{
    qDebug() << "../source/UI/showFileList.cpp" << __func__;
    ShowFileList *self = static_cast<ShowFileList *>(arg);
    QList<QPair<QString, QString>> tasks = self->m_copyTasks;
    QFile file;
    for (int i = 0; i < tasks.size(); ++i) {
        QString srcPath = tasks.at(i).first;
        QString dstPath = tasks.at(i).second;
        if (srcPath.isEmpty() || dstPath.isEmpty()) {
            qDebug() << __func__ << "empty task, skip:" << srcPath;
            continue;
        }
        qDebug() << "ffsdk::FileManager::copy start targetPath:" << dstPath;
        if (ffsdk::FileManager::exists(dstPath.toStdString())) {
            ffsdk::FileManager::remove(dstPath.toStdString());
            sync();
        }
        int ret = ffsdk::FileManager::copy(srcPath.toStdString(), dstPath.toStdString());
        if (ret < 0) {
            if (g_isUsbRemove) {
                qDebug() << "copy fail , usb remove";
                self->copyFail();
                return 0;
            }
            qDebug() << "copy file fail, copy error";
            g_isFail = true;
            continue;
        }
        qDebug() << "copy file finished.";
        QString srcMd5 = self->getMd5(srcPath);
        QString dstMd5 = self->getMd5(dstPath);
        qDebug() << __func__ << "srcFileMd5Str=" << srcMd5;
        qDebug() << __func__ << "dstFileMd5Str=" << dstMd5;
        if (srcMd5 != dstMd5) {
            if (ffsdk::FileManager::exists(dstPath.toStdString())) {
                ffsdk::FileManager::remove(dstPath.toStdString());
                sync();
            }
            sync();
            qDebug() << "copy file fail, md5 not same";
            g_isFail = true;
            continue;
        }
        if (QFileInfo(srcPath).suffix() == "3mf") {
            QString thumSrc;
            QString thumDst;
            if (self->m_fromWhere == 0) {
                thumSrc = QString("/data/3mf/usb/thum") + "/" + QFileInfo(srcPath).fileName() + ".png";
                thumDst = QString("/data/3mf/thum") + "/" + QFileInfo(dstPath).fileName() + ".png";
            } else if (self->m_fromWhere == 1) {
                thumSrc = QString("/data/3mf/thum") + "/" + QFileInfo(srcPath).fileName() + ".png";
                thumDst = QString("/data/3mf/usb/thum") + "/" + QFileInfo(dstPath).fileName() + ".png";
            }
            int tret = ffsdk::FileManager::copy(thumSrc.toStdString(), thumDst.toStdString());
            if (tret < 0 && g_isUsbRemove) {
                qDebug() << "copy fail , usb remove";
                self->copyFail();
                return 0;
            }
        }
        getConfigFile()->configFile()->updateFileModifyTime(dstPath.toStdString());
    }
    sync();
    qDebug() << "../source/UI/showFileList.cpp" << __func__ << "g_isFail : " << (g_isFail ? "true" : "false");
    if (g_isFail) {
        self->copyFail();
    } else {
        self->copySuccessful();
    }
    qDebug() << "..................copy progress finished...............";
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

