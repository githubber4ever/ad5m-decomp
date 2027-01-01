// Draft for 0x0013c3cc _ZN5Print19doAppExcludeObjectsESs
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtGui/QWidget>

#include <cstdint>
#include <deque>
#include <string>
#include <vector>

namespace Json {
enum ValueType {
    nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};
class Value {
public:
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    bool isMember(const char *key) const;
    bool isArray() const;
    unsigned int size() const;
    std::string asString() const;
    Value &operator[](const char *key);
    Value &operator[](int index);
};

class Reader {
public:
    struct ErrorInfo {
        uint8_t token_[0x0c];
        std::string message_;
        uint8_t extra_[0x04];
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    std::deque<Value *> nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};
} // namespace Json

struct EXCLUDE_OBJECT {
    std::string s_0;
    bool b_04;
    std::string s_2;
    std::string s_3;
    bool b_10;
    std::string s_1;
};

enum APIType {
    API_TYPE_0 = 0,
    API_TYPE_1 = 1
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType api, bool b1, bool b2);
};

class AppClient {
public:
    void appFastUpdateStatus();
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad0[0x144];
    AppClient *m_appClient;
};

class Ui_Print {
public:
    uint8_t pad0[0xd0];
    QWidget *btn;
};

class Print : public QWidget {
public:
    uint8_t padToUi[0x2c - sizeof(QWidget)];
    Ui_Print *ui;
    uint8_t padToSerial[0x60 - 0x30];
    SerialObject *m_serial;
    uint8_t padToState[0x110 - 0x64];
    int m_printState;
    uint8_t padToExclude[0x424 - 0x114];
    QList<EXCLUDE_OBJECT> m_exclude;

    void saveExcludeObjectsToRecovery();
    void doAppExcludeObjects(std::string objectJsonStr);
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_aeo() { return __func__; }

void Print::doAppExcludeObjects(std::string objectJsonStr)
{
    qDebug() << "../source/UI/print.cpp" << __func__ << "objectJsonStr: " << QString::fromStdString(objectJsonStr);
    if (m_printState != 2 && m_printState != 4) {
        qDebug() << "print state not play or paused, exclude object not allowed";
        return;
    }

    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(objectJsonStr, root, true)) {
        qWarning() << __func__ << "parse JSON fail";
        return;
    }
    if (!root.isMember("objects") || !root["objects"].isArray()) {
        qWarning() << __func__ << "no objects array";
        return;
    }

    Json::Value objects = root["objects"];
    std::vector<std::string> names;
    for (int i = 0; i < static_cast<int>(objects.size()); ++i) {
        names.push_back(objects[i].asString());
        qDebug() << __func__ << "exclude object: " << QString::fromStdString(objects[i].asString());
    }

    for (int i = 0; i < m_exclude.size(); ++i) {
        std::string name = m_exclude.at(i).s_0;
        for (size_t j = 0; j < names.size(); ++j) {
            if (names[j] == name && !m_exclude.at(i).b_10) {
                EXCLUDE_OBJECT obj;
                obj.s_0 = name;
                obj.b_04 = true;
                obj.s_2 = m_exclude.at(i).s_2;
                obj.s_3 = m_exclude.at(i).s_3;
                obj.b_10 = true;
                obj.s_1 = m_exclude.at(i).s_1;
                m_exclude.removeAt(i);
                m_exclude.insert(i, obj);
                QString gcode = "EXCLUDE_OBJECT NAME=" + QString::fromStdString(name);
                m_serial->sendGcodeCmd(gcode, false, API_TYPE_1, false, false);
                qDebug() << "../source/UI/print.cpp" << __func__ << "exclude gcode sent: " << gcode;
                break;
            }
        }
    }

    saveExcludeObjectsToRecovery();
    ui->btn->setStyleSheet("QToolButton{\nbackground-image: url(:/res/icon/dump/buildDump_c.png);\nborder:none;\n}");
    if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_appClient) {
        MainWindow::instMainWindow->m_appClient->appFastUpdateStatus();
    }
}
