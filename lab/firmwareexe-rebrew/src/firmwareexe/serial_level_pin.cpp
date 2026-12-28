#include <unistd.h>

#include <QtCore/QString>

enum APIType { API_TYPE_0 = 0 };

class SerialObject {
public:
    unsigned char pad[0x7b];
    unsigned char levelPinStatus;

    QString sendGcodeCmd(QString, bool, APIType, bool, bool);
    bool checkLevelPinStatus();
};

extern "C" QString::DataPtr _ZN7QString16fromAscii_helperEPKci(const char *, int);
extern "C" void _ZN7QString4freeEPNS_4DataE(QString::DataPtr);

struct InlineLevelString {
    QString::DataPtr data;

    InlineLevelString(const char *text)
        : data(_ZN7QString16fromAscii_helperEPKci(text, -1)) {}

    ~InlineLevelString() {
        if (!data->ref.deref())
            _ZN7QString4freeEPNS_4DataE(data);
    }
};

// The aliases keep the stock call ABI while selecting where QString cleanup is inlined.
extern "C" InlineLevelString sendWithInlineReply(
    SerialObject *, QString, bool, APIType, bool, bool)
    __asm__("_ZN12SerialObject12sendGcodeCmdE7QStringb7APITypebb");
union LevelPinArgument {
    QString text;
    LevelPinArgument(const char *command) : text(command) {}
    ~LevelPinArgument() {}
};

struct LevelPinArgumentCleanup {
    QString *text;
    ~LevelPinArgumentCleanup() {
        if (text)
            text->~QString();
    }
};

extern "C" QString sendWithArgumentReference(
    SerialObject *, const QString &, bool, APIType, bool, bool)
    __asm__("_ZN12SerialObject12sendGcodeCmdE7QStringb7APITypebb");

// ADDRESS: FIRMWAREEXE 0x000bb9c0
// SYMBOL: _ZN12SerialObject19checkLevelPinStatusEv
bool SerialObject::checkLevelPinStatus()
{
    sendGcodeCmd("QUERY_BUTTON button=check_level_pin", true, API_TYPE_0, false, false);
    for (int i = 0; i < 10; ++i) {
        sendWithInlineReply(this, "SET_PIN PIN=level_h1 VALUE=0", true, API_TYPE_0, false, false);
        usleep(500000);
        {
            LevelPinArgument arg("SET_PIN PIN=level_h1 VALUE=1");
            LevelPinArgumentCleanup cleanup{&arg.text};
            sendWithArgumentReference(this, arg.text, true, API_TYPE_0, false, false);
            if (!arg.text.data_ptr()->ref.deref())
                _ZN7QString4freeEPNS_4DataE(arg.text.data_ptr());
            cleanup.text = nullptr;
        }
        usleep(500000);
        sendWithInlineReply(this, "SET_PIN PIN=level_h1 VALUE=0", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=1", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("QUERY_BUTTON button=check_level_pin", true, API_TYPE_0, false, false).trimmed();
        if (levelPinStatus) {
            sendGcodeCmd("SET_PIN PIN=level_clear VALUE=0", true, API_TYPE_0, false, false);
            sendGcodeCmd("SET_PIN PIN=level_clear VALUE=1", true, API_TYPE_0, false, false);
            levelPinStatus = false;
            return true;
        }
        sleep(1);
    }
    return false;
}
