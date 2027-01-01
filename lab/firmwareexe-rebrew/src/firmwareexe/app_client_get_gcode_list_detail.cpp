#include <QtCore/QDebug>
#include <QtCore/QRegExp>
#include <QtCore/QString>

#include <stddef.h>
#include <stdint.h>
#include <string>

namespace ffsdk {
class FileManager {
public:
    static std::string fileName(const std::string &path);
};
}

struct GcodeFileInfo {
    int printingTime;          // +0x00
    int gcodeToolCnt;          // +0x04
    int useMatlStation;        // +0x08
    uint8_t pad_0c[0x10];      // +0x0c..0x1b
    float filamentWeight;      // +0x1c
    uint8_t pad_20[0x0c];      // +0x20..0x2b
    float totalFilamentWeight; // +0x2c
    QString fileName;          // +0x30
    QString materialName;      // +0x34
    QString materialColor;     // +0x38
};

class PrintList {
public:
    static PrintList *getInstance();
    bool getFileIfsEnable(QString fileName);
    QString getFileSlotId(QString fileName);
    GcodeFileInfo getFileInfoOrParse(const QString &filePath);
};

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    struct ObjectValues;
    struct CommentInfo {
        char *comment_;
        CommentInfo();
        ~CommentInfo();
    };
    union {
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
    Value(int value);
    Value(unsigned int value);
    Value(double value);
    Value(bool value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();

    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
    Value &append(Value &&value);
    bool isMember(const char *key) const;
    bool isObject() const;
    bool isNull() const;
    bool isArray() const;
    bool isString() const;
    bool isInt() const;
    bool isBool() const;
    bool isDouble() const;
    unsigned int size() const;
    int asInt() const;
    unsigned int asUInt() const;
    bool asBool() const;
    float asFloat() const;
    double asDouble() const;
    std::string asString() const;
};

} // namespace Json

class AppClient {
public:
    Json::Value getGcodeListDetail(GcodeFileInfo info, std::string storageUrl,
                                  std::string storageKey);
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_gld() { return __func__; }

// Draft for 0x001c8a94 (_ZN9AppClient18getGcodeListDetailE13GcodeFileInfoSsSs)
Json::Value AppClient::getGcodeListDetail(GcodeFileInfo info, std::string storageUrl,
                                         std::string storageKey)
{
    Json::Value detail;
    detail["name"] = ffsdk::FileManager::fileName(info.fileName.toStdString());
    detail["storageUrl"] = storageUrl;
    detail["storageKey"] = storageKey;
    detail["printingTime"] = info.printingTime;
    detail["totalFilamentWeight"] = static_cast<double>(info.totalFilamentWeight);
    qDebug() << __func__ << 4741 << "file:" << info.fileName
             << "printingTime:" << info.printingTime
             << "totalFilamentWeight:" << info.totalFilamentWeight;

    Json::Value toolDatas(Json::arrayValue);
    const bool ifsEnabled = PrintList::getInstance()->getFileIfsEnable(info.fileName);
    detail["useMatlStation"] = info.gcodeToolCnt > 0 && ifsEnabled;
    detail["gcodeToolCnt"] = info.gcodeToolCnt;

    Json::Value tool;
    const QString slotIds = PrintList::getInstance()->getFileSlotId(info.fileName);
    if (info.useMatlStation & 1) {
        const std::string materialColor = info.materialName
            .section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
        const std::string materialName = info.materialColor
            .section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
        const QString slot = slotIds.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed();

        tool["toolID"] = 0;
        tool["slotID"] = slot.toInt();
        tool["materialName"] = materialName;
        tool["materialColor"] = materialColor;
        tool["filamentWeight"] = static_cast<double>(info.filamentWeight);
        toolDatas[0] = tool;
        qDebug() << __func__ << 4767 << "i:" << 0 << "count:" << 0
                 << "filamentWeight:" << info.filamentWeight;
    }

    detail["gcodeToolDatas"] = toolDatas;
    return detail.isNull() ? Json::Value() : std::move(detail);
}

static std::string __attribute__((used)) _ctx_tss_0(const QString &q1, const QString &q2, const QString &q3) { return q1.toStdString() + q2.toStdString() + q3.toStdString(); }
static std::string __attribute__((used)) _ctx_tss_1(const QString &q1, const QString &q2, const QString &q3) { return q1.toStdString() + q2.toStdString() + q3.toStdString(); }
static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
