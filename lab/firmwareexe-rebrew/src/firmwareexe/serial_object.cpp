#include <stdint.h>

struct QString {
    void *d;
};

class SerialObject {
public:
    uint8_t pad0[0x19];
    bool m_canPoweroff;         // +0x19
    uint8_t pad1[0x56];
    bool m_hostHappendError;    // +0x70
    bool m_stopBuild;           // +0x71
    uint8_t pad2[0x02];
    bool m_sendG28Status;       // +0x74
    bool m_saveConfig;          // +0x75
    bool m_connectFlashPrint;   // +0x76
    uint8_t pad3[0x03];
    bool m_rightFilamentDetect; // +0x7a
    uint8_t pad4[0xc5];
    int m_printFileTemperature; // +0x140

    void slot_bedMeshInfo(QString info);
    void setShutDown();
    void stopBuild();
    void sendG28Status(bool status);
    void startRecvPthread();
    void doApiAsyncRecv();
    void setRightFilamentDetect(bool enable);
    void setSaveConfig(bool enable);
    void setConnectFlashPrint(bool connected);
    void setCanPoweroff(bool enable);
    void hostHappendError();
    void printFileTemperature(int temp);
};

// ADDRESS: FIRMWAREEXE 0x000b5500
void SerialObject::slot_bedMeshInfo(QString)
{
}

// ADDRESS: FIRMWAREEXE 0x000b5504
void SerialObject::setShutDown()
{
}

// ADDRESS: FIRMWAREEXE 0x000b57dc
void SerialObject::stopBuild()
{
    m_stopBuild = true;
}

// ADDRESS: FIRMWAREEXE 0x000b57e4
void SerialObject::sendG28Status(bool status)
{
    m_sendG28Status = status;
}

// ADDRESS: FIRMWAREEXE 0x000b580c
void SerialObject::startRecvPthread()
{
}

// ADDRESS: FIRMWAREEXE 0x000b5814
void SerialObject::doApiAsyncRecv()
{
}

// ADDRESS: FIRMWAREEXE 0x000b5850
void SerialObject::setRightFilamentDetect(bool enable)
{
    m_rightFilamentDetect = enable;
}

// ADDRESS: FIRMWAREEXE 0x000b5858
void SerialObject::setSaveConfig(bool enable)
{
    m_saveConfig = enable;
}

// ADDRESS: FIRMWAREEXE 0x000b5860
void SerialObject::setConnectFlashPrint(bool connected)
{
    m_connectFlashPrint = connected;
}

// ADDRESS: FIRMWAREEXE 0x000b6624
void SerialObject::setCanPoweroff(bool enable)
{
    m_canPoweroff = enable;
}

// ADDRESS: FIRMWAREEXE 0x000b6758
void SerialObject::hostHappendError()
{
    m_hostHappendError = true;
}

// ADDRESS: FIRMWAREEXE 0x000b78b8
void SerialObject::printFileTemperature(int temp)
{
    m_printFileTemperature = temp;
}
