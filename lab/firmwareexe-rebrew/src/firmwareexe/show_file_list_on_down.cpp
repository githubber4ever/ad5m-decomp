#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QPair>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QToolButton>

#include <string>
#include <vector>

static const char *__attribute__((used)) s_on_down_rodata_anchor() { return __func__; }
static const QString ICON_PATH = ":/res/icon/";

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
};
} // namespace ffsdk

enum ShowFilesFromWhere { SHOW_FILES_USB, SHOW_FILES_LOCAL, SHOW_FILES_QUEUE };

QPixmap readFileGetPixmap(const QString &path, int width, int height, bool flag);

struct FileListClickUi {
    char pad00[0x18];
    QToolButton *back;
    char pad1c[0x54];
    QToolButton *pageLabel;
    QToolButton *up;
    QToolButton *down;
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

    void refreshCheckBox(int index, const QString &path);

public:
    void on_down_pressed();
};

// Draft for 0x0006ff7c (_ZN12ShowFileList15on_down_pressedEv)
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
