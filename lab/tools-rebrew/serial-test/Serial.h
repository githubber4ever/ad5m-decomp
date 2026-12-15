#ifndef SERIAL_H
#define SERIAL_H

#include <string>
#include <termios.h>

class Serial {
public:
    Serial(const std::string& dev);
    ~Serial();

    int open();
    int close();
    const std::string& errmsg();
    int send(const std::string& msg);
    int recv(std::string& msg);

private:
    int m_fd;
    std::string m_dev;
    struct termios m_old_tio;
    struct termios m_new_tio;
    std::string m_errmsg;
    char* m_buf;
    size_t m_buf_size;
    size_t m_buf_start;
    size_t m_buf_end;
};

#endif
