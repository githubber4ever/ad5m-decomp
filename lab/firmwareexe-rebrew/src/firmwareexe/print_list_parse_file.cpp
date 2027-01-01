#include <stddef.h>
#include <stdint.h>
#include <unistd.h>
#include <deque>
#include <fstream>
#include <map>
#include <string>

#include <QtCore/QString>

namespace Json {
enum ValueType {
    nullValue = 0,
    objectValue = 6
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
    bool removeIndex(unsigned int index, Value *removed);
    void clear();
    std::string asString() const;
    std::string toStyledString() const;
    bool asBool() const;
    int asInt() const;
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
    typedef std::deque<Value *> Nodes;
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
    bool parse(std::istream &is, Value &root, bool collectComments = true);
};
} // namespace Json

class PrintList {
public:
    Json::Value parseFile();
    bool creatSoltIdFile();
};

// Draft for 0x000ab648. Stream and Qt temporary cleanup differ.
Json::Value PrintList::parseFile() {
    Json::Reader reader;
    Json::Value root;
    root = Json::Value(Json::objectValue);
    const char *const slotFile = "/usr/data/config/fileSlotId.json";
    if (access(slotFile, F_OK) < 0) {
        creatSoltIdFile();
        return root;
    }
    std::fstream file;
    file.open(slotFile, std::ios::in);
    if (file.is_open()) {
        if (reader.parse(file, root, true)) {
            file.close();
            const std::string styled = root.toStyledString();
            const QString text = QString::fromStdString(styled);
            if (text.indexOf("[") == -1 && text.indexOf("]") == -1) {
                creatSoltIdFile();
                root.clear();
            }
        } else {
            file.close();
        }
    }
    return root;
}
