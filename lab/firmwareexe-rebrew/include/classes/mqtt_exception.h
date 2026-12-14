#ifndef REBREW_SCAFFOLD_MQTT_EXCEPTION_H
#define REBREW_SCAFFOLD_MQTT_EXCEPTION_H

#include <stdexcept>
#include <string>

namespace mqtt {

enum ReasonCode { SUCCESS = 0 };

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x00398160, 12B WEAK sec15,
// base _ZTISt13runtime_error @0x6a1648) & vtable (_ZTV @ 0x00398270,
// 20B WEAK sec15: [0, _ZTI, D1 @0x430f8, D0 @0x43260, what @0x2ef20]).
// Matches third_party/paho.mqtt.cpp mqtt::exception layout:
// runtime_error base, then int rc_, ReasonCode, std::string msg_.
class exception : public std::runtime_error /* +0x0 */ {
public:
    explicit exception(int rc);
    explicit exception(int rc, ReasonCode reasonCode);
    exception(int rc, ReasonCode reasonCode, const std::string &msg);
    exception(int rc, const std::string &msg);
    static std::string printable_error(int rc, int reasonCode,
                                       const std::string &msg);
    int get_return_code() const;
    std::string get_error_str() const;
    int get_reason_code() const;
    std::string get_reason_code_str() const;
    std::string get_message() const;
    std::string to_string() const;

private:
    int rc_;
    ReasonCode reasonCode_;
    std::string msg_;
};

} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_EXCEPTION_H
