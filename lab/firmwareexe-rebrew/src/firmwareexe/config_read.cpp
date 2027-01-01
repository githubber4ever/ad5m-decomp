#include <stddef.h>
#include <stdint.h>
#include <unistd.h>
#include <deque>
#include <fstream>
#include <map>
#include <stack>
#include <string>

#include <QtCore/QDebug>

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
    } value_; // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c
    ptrdiff_t start_;       // +0x10
    ptrdiff_t limit_;       // +0x14 (sizeof == 0x18)

    Value(ValueType type = nullValue);
    Value(int v);
    Value(unsigned int v);
    Value(long long v);
    Value(double v);
    Value(bool v);
    Value(const std::string &v);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    std::string toStyledString() const;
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
    bool parse(std::istream &document, Value &root, bool collectComments = true);
};
static_assert(sizeof(Value) == 0x18, "Json::Value layout");
static_assert(sizeof(Reader::ErrorInfo) == 0x14, "Json::Reader::ErrorInfo layout");
static_assert(offsetof(Reader, errors_) == 0x28, "Json::Reader::errors_ offset");
static_assert(offsetof(Reader, document_) == 0x50, "Json::Reader::document_ offset");
static_assert(offsetof(Reader, commentsBefore_) == 0x68, "Json::Reader::commentsBefore_ offset");
} // namespace Json

class Config {
public:
    int readFromConfig();

private:
    Json::Value m_rootJson;
};

static inline bool restoreConfigFromBackup(const char *configPath, const char *backupPath)
{
    unlink(configPath);
    sync();
    std::ifstream backup(backupPath, std::ios::binary);
    std::ofstream config(configPath, std::ios::binary);
    if (!backup.is_open() || !config.is_open()) {
        qCritical() << "../source/config/Config.cpp" << __func__
                    << "restore open file error, backup:" << backupPath;
        return false;
    }

    config << backup.rdbuf();
    backup.close();
    config.close();
    sync();
    qCritical() << "../source/config/Config.cpp" << __func__
                << "config restored from backup:" << configPath;
    return true;
}

// Draft for 0x000f65dc. Stream construction and exception cleanup differ.
int Config::readFromConfig()
{
    const char *const configPath = "/opt/config/Adventurer5M.json";
    const char *const backupPath = "/data/AppConfig/Adventurer5M.json.bak";
    const char *const sourceFile = "../source/config/Config.cpp";
    Json::Reader reader;
    if (access(configPath, F_OK) >= 0) {
        std::fstream config(configPath, std::ios::in);
        if (config.is_open()) {
            const bool parsed = reader.parse(config, m_rootJson, true);
            config.close();
            if (parsed)
                return 0;
            qCritical() << sourceFile << __func__ << "parse json error, trying recovery.";
        } else {
            qDebug() << sourceFile << __func__ << "open config file error.";
        }
    } else {
        qDebug() << sourceFile << __func__ << "No find config file";
    }

    if (access(backupPath, F_OK) >= 0) {
        if (restoreConfigFromBackup(configPath, backupPath)) {
            std::fstream config(configPath, std::ios::in);
            if (config.is_open()) {
                const bool parsed = reader.parse(config, m_rootJson, true);
                config.close();
                if (parsed) {
                    qCritical() << sourceFile << __func__ << "recovery from backup success.";
                    return 0;
                }
                qCritical() << sourceFile << __func__ << "recovery from backup failed, using defaults.";
            }
            return -1;
        }
    }
    qCritical() << sourceFile << __func__ << "backup not available, using defaults.";
    return -1;
}
