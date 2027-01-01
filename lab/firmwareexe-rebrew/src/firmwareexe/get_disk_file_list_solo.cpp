#include <list>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QPair>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>

static const char *__attribute__((used)) s_get_disk_rodata_anchor() { return __func__; }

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
} // namespace ffsdk

enum ShowFilesFromWhere { SHOW_FILES_USB, SHOW_FILES_LOCAL, SHOW_FILES_QUEUE };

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
    void *ui;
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

    void getDiskFileList(QString path);
    QString DatetimeToString(long timestamp);
    void prepareShowWidget();
    void startPthreadUncompress();
    void visibleBtn(bool visible);
};

// Draft for 0x0006cf30 (_ZN12ShowFileList15getDiskFileListE7QString)

extern template void std::list<ffsdk::FileInfo>::sort(compare_character_AZ);
extern template void std::list<ffsdk::FileInfo>::sort(compare_character_time);
extern template void std::vector<ffsdk::FileInfo>::_M_emplace_back_aux(const ffsdk::FileInfo &);
extern template std::vector<ffsdk::FileInfo>::~vector();
extern template std::vector<std::string>::~vector();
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
