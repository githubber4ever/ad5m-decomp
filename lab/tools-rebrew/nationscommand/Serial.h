#ifndef SERIAL_H
#define SERIAL_H

#include <string>
#include <termios.h>

class Serial {
public:
    Serial();
    ~Serial();

    int check_serial();
    int open_serial(std::string port, unsigned int baudrate, unsigned int databits, char parity, unsigned int stopbits);
    int close_serial();
    int serial_send(unsigned char* data, int len);
    int serial_recv(unsigned char* data, int len);
    int serial_flush();

private:
    std::string m_port;
    unsigned int m_baudrate;
    unsigned int m_databits;
    unsigned int m_stopbits;
    char m_parity;
    bool m_is_open;
    int m_fd;
    struct termios m_old_tio;
    struct termios m_new_tio;
};

#endif
