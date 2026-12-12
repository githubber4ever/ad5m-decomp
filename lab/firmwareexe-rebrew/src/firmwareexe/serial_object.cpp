#include <stdint.h>

class SerialObject {
public:
    uint8_t pad[0x71];
    bool m_stopBuild;

    void stopBuild();
};

// ADDRESS: FIRMWAREEXE 0x000b57dc
void SerialObject::stopBuild()
{
    m_stopBuild = true;
}
