#ifndef REBREW_SCAFFOLD_MQTT_SERVER_RESPONSE_H
#define REBREW_SCAFFOLD_MQTT_SERVER_RESPONSE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e904) & vtable (_ZTV @ 0x0069e948)
// Stock _ZTVN4mqtt15server_responseE 16B @0x69e948 (.data.rel.ro,
// WEAK): [0, _ZTI@0x69e904, D1@0x37e3f8, D0@0x37e41c] = concrete
// virtual ~dtor only; _ZTI 8B @0x69e904 -> _ZTS @0x62861c (25B).
// Derived connect/subscribe/unsubscribe_response _ZTVs are likewise
// 16B dtor-only (e.g. connect _ZTV @0x69e958 [0,_ZTI@0x69e90c,
// D1@0x37e5a8, D0@0x37e6a8]). Former spelling `class
// mqtt::server_response` at namespace scope did not compile
// ('mqtt' has not been declared); enclosing namespace fixes it
// without changing mangled names (_ZN4mqtt15server_response...).
namespace mqtt {
class server_response {
public:
    virtual ~server_response();
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0037e3f8: mqtt::server_response::~server_response()
    // slot[ 1] @ 0x0037e41c: mqtt::server_response::~server_response()

    // --- Discovered methods (.symtab) ---
    // 0x0037e3f8 (36 B) _ZN4mqtt15server_responseD2Ev
    //   mqtt::server_response::~server_response();
    // 0x0037e3f8 (36 B) _ZN4mqtt15server_responseD1Ev
    //   mqtt::server_response::~server_response();
    // 0x0037e41c (40 B) _ZN4mqtt15server_responseD0Ev
    //   mqtt::server_response::~server_response();
};
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_SERVER_RESPONSE_H
