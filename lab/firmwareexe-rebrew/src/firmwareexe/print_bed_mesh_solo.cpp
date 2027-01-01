// Draft for 0x00133acc (_ZN5Print18getBedMeshMapValueEv)
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QLabel>
#include <deque>
#include <map>
#include <stdint.h>
#include <stack>
#include <string>

static const char *__attribute__((used)) s_rodata_anchor_gbmmv() { return __func__; }

namespace Json {
enum ValueType {
    nullValue = 0
};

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
    Value(const Value &other);
    ~Value();
    Value &operator[](unsigned int index);
    Value &operator[](const char *key);
    unsigned int size() const;
    bool isObject() const;
    float asFloat() const;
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
    typedef std::stack<Value *> Nodes;
    Nodes nodes_;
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

enum APIType { API_TYPE_0 };

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool waitForReply, APIType type, bool flag1, bool flag2);
};

struct BedMeshUi {
    char pad00[8];
    QLabel *labelMin;
    QLabel *labelMax;
};

class Print {
    char pad00[0x2c];
    BedMeshUi *ui;
    char pad30[0x30];
    SerialObject *m_serial;

    static QString tr(const char *text) { return staticMetaObject.tr(text, 0); }

public:
    static const QMetaObject staticMetaObject;
    void getBedMeshMapValue();
};

void Print::getBedMeshMapValue()
{
    QString response = m_serial->sendGcodeCmd("BED_MESH_MAP", true, API_TYPE_0, false, false);
    response = response.replace("mesh_map_output", "").trimmed();
    response = response.replace("ok", "").trimmed();
    qDebug() << __func__ << "bed_mesh_map: " << response;

    Json::Value root;
    float zValues[25] = {};
    bool parsed;
    {
        Json::Reader reader;
        parsed = reader.parse(response.toStdString(), root);
    }
    if (!parsed) {
        qDebug() << __func__ << "parse register response data error\n";
        return;
    }

    if (root.isObject()) {
        Json::Value zPositions = root["z_positions"];
        int count = 0;
        for (unsigned int row = 0; row < zPositions.size(); ++row) {
            float *next = zValues + count;
            for (unsigned int column = 0; column < 5; ++column) {
                qDebug() << "arrayNum" << zPositions[row][column].asFloat();
                if (count == 25)
                    break;
                *next++ = zPositions[row][column].asFloat();
                ++count;
            }
        }
    }

    for (int end = 24; end >= 0; --end) {
        float *current = zValues;
        for (int i = 0; i < end; ++i, ++current) {
            const float left = current[0];
            const float right = current[1];
            if (left > right) {
                current[0] = right;
                current[1] = left;
            }
        }
    }
    ui->labelMin->setText(tr("Min: ") + QString().number(zValues[0]));
    ui->labelMax->setText(tr("Max: ") + QString().number(zValues[24]));
}
