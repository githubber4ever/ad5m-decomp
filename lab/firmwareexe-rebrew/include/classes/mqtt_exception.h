#ifndef REBREW_SCAFFOLD_MQTT_EXCEPTION_H
#define REBREW_SCAFFOLD_MQTT_EXCEPTION_H

// LIBRARY audit 2026-12-15: mirrors third_party/paho.mqtt.cpp
// v1.2.0 mqtt/exception.h + types.h (LIBRARY lane); template
// bodies instantiate in match-lib TUs, never first-party rows.
#include <ostream>
#include <stdexcept>
#include <string>
#include <typeinfo>

namespace mqtt {

/** Bring std::bad_cast into the mqtt namespace (upstream exception.h). */
using bad_cast = std::bad_cast;

// Mirrors third_party/paho.mqtt.cpp mqtt::ReasonCode (types.h).
// Was truncated to SUCCESS only, so code naming any other enumerator
// (or MQTTPP_V3_CODE, compared in printable_error/get_reason_code)
// failed to compile against this scaffold. Values unchanged (enum
// storage is 4B); SUCCESS=0 alias pair kept as upstream.
enum ReasonCode {
    SUCCESS = 0,
    NORMAL_DISCONNECTION = 0,
    GRANTED_QOS_0 = 0,
    GRANTED_QOS_1 = 1,
    GRANTED_QOS_2 = 2,
    DISCONNECT_WITH_WILL_MESSAGE = 4,
    NO_MATCHING_SUBSCRIBERS = 16,
    NO_SUBSCRIPTION_FOUND = 17,
    CONTINUE_AUTHENTICATION = 24,
    RE_AUTHENTICATE = 25,
    UNSPECIFIED_ERROR = 128,
    MALFORMED_PACKET = 129,
    PROTOCOL_ERROR = 130,
    IMPLEMENTATION_SPECIFIC_ERROR = 131,
    UNSUPPORTED_PROTOCOL_VERSION = 132,
    CLIENT_IDENTIFIER_NOT_VALID = 133,
    BAD_USER_NAME_OR_PASSWORD = 134,
    NOT_AUTHORIZED = 135,
    SERVER_UNAVAILABLE = 136,
    SERVER_BUSY = 137,
    BANNED = 138,
    SERVER_SHUTTING_DOWN = 139,
    BAD_AUTHENTICATION_METHOD = 140,
    KEEP_ALIVE_TIMEOUT = 141,
    SESSION_TAKEN_OVER = 142,
    TOPIC_FILTER_INVALID = 143,
    TOPIC_NAME_INVALID = 144,
    PACKET_IDENTIFIER_IN_USE = 145,
    PACKET_IDENTIFIER_NOT_FOUND = 146,
    RECEIVE_MAXIMUM_EXCEEDED = 147,
    TOPIC_ALIAS_INVALID = 148,
    PACKET_TOO_LARGE = 149,
    MESSAGE_RATE_TOO_HIGH = 150,
    QUOTA_EXCEEDED = 151,
    ADMINISTRATIVE_ACTION = 152,
    PAYLOAD_FORMAT_INVALID = 153,
    RETAIN_NOT_SUPPORTED = 154,
    QOS_NOT_SUPPORTED = 155,
    USE_ANOTHER_SERVER = 156,
    SERVER_MOVED = 157,
    SHARED_SUBSCRIPTIONS_NOT_SUPPORTED = 158,
    CONNECTION_RATE_EXCEEDED = 159,
    MAXIMUM_CONNECT_TIME = 160,
    SUBSCRIPTION_IDENTIFIERS_NOT_SUPPORTED = 161,
    WILDCARD_SUBSCRIPTIONS_NOT_SUPPORTED = 162,
    MQTTPP_V3_CODE = 255
};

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
    static std::string error_str(int rc);
    static std::string reason_code_str(int reasonCode);
    static std::string printable_error(int rc, int reasonCode,
                                       const std::string &msg);
    int get_return_code() const;
    std::string get_error_str() const;
    int get_reason_code() const;
    std::string get_reason_code_str() const;
    std::string get_message() const;
    std::string to_string() const;

protected:
    int rc_;
    ReasonCode reasonCode_;
    std::string msg_;
};

/**
 * mqtt::missing_response is declared canonically in
 * mqtt_missing_response.h (per-class scaffold header: _ZTI
 * @0x0069e8f8 / _ZTV @0x0069e930, C1ERKSs @0x0037e734). It was
 * duplicated here, which made including mqtt_missing_response.h
 * (it includes this header) fail with a redefinition of
 * mqtt::missing_response. Include mqtt_missing_response.h for
 * the subclass; upstream also spells it here (exception.h):
 * inline ctor forwards to exception(-1, "Missing "+rsp+" response").
 * timeout_error/persistence_exception/security_exception have no
 * symbols in firmwareExe (only missing_response is instantiated).
 */

/** Stream inserter (upstream exception.h operator<<). */
inline std::ostream &operator<<(std::ostream &os, const exception &exc)
{
    os << exc.what();
    return os;
}

} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_EXCEPTION_H
