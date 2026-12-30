#include <QtCore/QRegExp>
#include <QtCore/QString>

#include <cstdint>
#include <string>

namespace ffsdk {
class FileManager {
public:
    static std::string fileName(const std::string &path);
};
} // namespace ffsdk

struct GcodeFileInfo {
    int f00;           // +0x00 printingTime
    int f04;           // +0x04 gcodeToolCnt
    int f08;           // +0x08 useMatlStation
    uint8_t pad0c[0x10];
    float arr2[4];     // +0x1c..+0x2b
    float f2c;         // +0x2c totalFilamentWeight
    QString s30;       // +0x30 fileName
    QString s34;       // +0x34 materialColor
    QString s38;       // +0x38 materialName
};

class PrintList {
public:
    static PrintList *getInstance();
    bool getFileIfsEnable(QString fileName);
    QString getFileSlotId(QString fileName);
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
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(double value);
    Value(bool value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
};
} // namespace Json

class AppClient {
public:
    uint8_t pad00[0x424];
    std::string m_s424; // +0x424

    Json::Value getGcodeDetail(GcodeFileInfo info);
};

// ADDRESS: FIRMWAREEXE 0x001b2cbc
// SYMBOL: _ZN9AppClient14getGcodeDetailE13GcodeFileInfo
Json::Value AppClient::getGcodeDetail(GcodeFileInfo info)
{
    Json::Value detail(Json::nullValue);
    detail["name"] = ffsdk::FileManager::fileName(info.s30.toStdString());
    detail["printingTime"] = info.f00;
    detail["totalFilamentWeight"] = static_cast<double>(info.f2c);
    Json::Value datas;
    datas = Json::Value(Json::arrayValue);
    bool ifs = PrintList::getInstance()->getFileIfsEnable(info.s30);
    detail["useMatlStation"] = (info.f04 > 0 && ifs);
    detail["gcodeToolCnt"] = info.f04;
    Json::Value item(Json::nullValue);
    QString slotIds = PrintList::getInstance()->getFileSlotId(info.s30);
    for (int i = 0; i < 1; ++i) {
        if (info.f08 & (1 << i)) {
        std::string color = info.s34.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
        std::string mat = info.s38.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
        QString slot = slotIds.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed();
        item["toolID"] = 0;
        item["slotID"] = slot.toInt();
        item["materialName"] = mat;
        item["materialColor"] = color;
        item["filamentWeight"] = static_cast<double>(info.arr2[0]);
        datas[i] = item;
        }
    }
    detail["gcodeToolDatas"] = datas;
    detail["storageUrl"] = m_s424;
    return detail;
}

static std::string __attribute__((used)) _ctx_tss_0(const QString &q1, const QString &q2, const QString &q3) { return q1.toStdString() + q2.toStdString() + q3.toStdString(); }
static std::string __attribute__((used)) _ctx_tss_1(const QString &q1, const QString &q2, const QString &q3) { return q1.toStdString() + q2.toStdString() + q3.toStdString(); }
static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
