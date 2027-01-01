#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <cstdint>
#include <string>
#include <vector>

namespace ffsdk {
enum FileType { TYPE_NONE, TYPE_FILE, TYPE_DIR };
struct FileInfo {
    FileType type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};
} // namespace ffsdk

enum ShowFilesFromWhere { SHOW_FILES_USB, SHOW_FILES_LOCAL, SHOW_FILES_QUEUE };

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
public:
    static MainWindow *instMainWindow;
    QString getPrintFileName();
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

public:
    void slot_click_btn_clicked();
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_sflsc() { return __func__; }

// Draft for 0x0006eb48 (_ZN12ShowFileList22slot_click_btn_clickedEv)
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
