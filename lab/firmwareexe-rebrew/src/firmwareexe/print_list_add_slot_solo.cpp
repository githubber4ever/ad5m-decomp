#include <cstddef>
#include <cstdint>
#include <fstream>
#include <map>
#include <string>
#include <unistd.h>

#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

namespace Json {
enum ValueType { nullValue = 0 };
class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(bool value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](int index);
    Value &operator[](const char *key);
    Value &append(const Value &value);
    unsigned int size() const;
    bool isObject() const;
    bool isMember(const char *key) const;
    std::string asString() const;
    std::string toStyledString() const;
};
} // namespace Json

class PrintList : public QObject {
public:
    Json::Value parseFile();
    void creatSoltIdFile();
    void addFileSlotIdToJson(QString filePath, int *slotIds, int count, bool ifsEnable);
};

// Draft for 0x000ac3c0 (_ZN9PrintList19addFileSlotIdToJsonE7QStringPiib)
void PrintList::addFileSlotIdToJson(QString filePath, int *slotIds, int count, bool ifsEnable) {
    Json::Value root;
    root = parseFile();
    QFileInfo fileInfo(filePath);
    QString slotIdStr;
    slotIdStr = QString();
    if (count & 1) {
        QString tmp;
        slotIdStr += QString::number(slotIds[0]) + ";";
    }
    if (root.isObject() && root.isMember("FileSoltId")) {
        Json::Value arr = root["FileSoltId"];
        std::string name;
        bool found = false;
        for (unsigned int i = 0; i < arr.size(); ++i) {
            name = arr[(int)i]["name"].asString();
            if (name == fileInfo.fileName().toStdString()) {
                found = true;
                arr[(int)i]["name"] = Json::Value(fileInfo.fileName().toStdString());
                arr[(int)i]["slotId"] = Json::Value(slotIdStr.toStdString());
                arr[(int)i]["IFSEnable"] = Json::Value(ifsEnable);
                break;
            }
        }
        if (!found) {
            Json::Value item;
            item["name"] = Json::Value(fileInfo.fileName().toStdString());
            item["slotId"] = Json::Value(slotIdStr.toStdString());
            item["IFSEnable"] = Json::Value(ifsEnable);
            arr.append(item);
        }
        root["FileSoltId"] = arr;
    } else {
        creatSoltIdFile();
        root = parseFile();
        if (root.isMember("FileSoltId")) {
            Json::Value arr = root["FileSoltId"];
            Json::Value item;
            item["name"] = Json::Value(fileInfo.fileName().toStdString());
            item["slotId"] = Json::Value(slotIdStr.toStdString());
            item["IFSEnable"] = Json::Value(ifsEnable);
            arr.append(item);
            root["FileSoltId"] = arr;
        }
    }
    std::fstream out("/usr/data/config/fileSlotId.json", std::ios::out | std::ios::trunc);
    if (out.is_open()) {
        out << root.toStyledString();
        out.close();
        sync();
    }
}
