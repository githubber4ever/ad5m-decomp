#include <cstddef>
#include <cstdint>
#include <fstream>
#include <map>
#include <string>
#include <unistd.h>

#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QXmlStreamReader>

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

class SliceInfo {
public:
    int f00;
    int f04;
    int f08;
    float f0c;
    QString s10;
    QString s14;
    QString s18;
    ~SliceInfo() {}
};

class PrintList : public QObject {
public:
    Json::Value parseFile();
    void creatSoltIdFile();
    void addFileSlotIdToJson(QString filePath, int *slotIds, int count, bool ifsEnable);
    SliceInfo read3mfSliceConfigFile(QString filePath);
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

// CTX-copy of 0x000ad2ec (_ZN9PrintList22read3mfSliceConfigFileE7QString) for real-TU inlining context
SliceInfo PrintList::read3mfSliceConfigFile(QString filePath)
{
    SliceInfo info;
    info.s14 = "";
    info.s10 = "";
    info.f00 = 0;
    info.f0c = 0;
    info.f04 = 0;

    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly)) {
        QXmlStreamReader xml(&file);
        while (!xml.atEnd() && !xml.hasError()) {
            xml.readNext();
            if (xml.tokenType() == QXmlStreamReader::StartElement && xml.name() == "filament") {
                QXmlStreamAttributes attributes = xml.attributes();
                for (auto &attribute : attributes) {
                    if (attribute.name().toString() == "id") {
                        int id = attribute.value().toString().toInt() - 1;
                        info.f00 |= 1 << id;
                        ++info.f04;
                    }
                    if (attribute.name().toString() == "type")
                        info.s10 += attribute.value().toString() + ";";
                    if (attribute.name().toString() == "color")
                        info.s14 += attribute.value().toString() + ";";
                    if (attribute.name().toString() == "used_g")
                        info.s18 += attribute.value().toString() + ";";
                }
            }
            if (xml.tokenType() == QXmlStreamReader::StartElement && xml.name() == "metadata") {
                QXmlStreamAttributes attributes = xml.attributes();
                bool weight = false;
                bool prediction = false;
                for (auto &attribute : attributes) {
                    if (attribute.value().toString() == "prediction") {
                        prediction = true;
                    } else if (attribute.value().toString() == "weight") {
                        weight = true;
                    } else {
                        if (prediction && attribute.name().toString() == "value")
                            info.f08 = attribute.value().toString().toInt();
                        if (weight && attribute.name().toString() == "value")
                            info.f0c = attribute.value().toString().toFloat();
                    }
                }
            }
        }
    }
    file.close();
    return info;
}
