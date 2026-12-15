#ifndef PARSEINPUTPARAM_H
#define PARSEINPUTPARAM_H

#include <string>

struct input_param {
    bool help;
    bool scan;
    bool connect;
    std::string port;
    unsigned int baudrate;
    unsigned int databits;
    char parity;
    unsigned int stopbits;
    bool download;
    unsigned int addr;
    std::string filepath;
    bool eall;
    bool esec;
    bool verify;
    bool erase;
    bool reset;
    bool jump;
};

class ParseInputParam {
public:
    ParseInputParam();
    ~ParseInputParam();

    void parse_command_input_paramter(int argc, char* argv[], input_param& param);
    void show_help_info();

private:
    input_param m_param;
};

#endif
