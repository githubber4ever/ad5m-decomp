#include "ParseInputParam.h"

#include <cstdlib>
#include <getopt.h>
#include <iostream>

ParseInputParam::ParseInputParam()
{
    m_param.help = false;
    m_param.scan = false;
    m_param.connect = false;
    m_param.port = "/dev/ttyS5";
    m_param.baudrate = 9600;
    m_param.databits = 8;
    m_param.parity = 'n';
    m_param.stopbits = 1;
    m_param.download = false;
    m_param.addr = 0x08000000;
    m_param.filepath = "";
    m_param.eall = false;
    m_param.esec = false;
    m_param.verify = false;
    m_param.erase = false;
    m_param.reset = false;
    m_param.jump = false;
}

ParseInputParam::~ParseInputParam()
{
}

void ParseInputParam::parse_command_input_paramter(int argc, char* argv[], input_param& param)
{
    int opt;
    struct option long_options[] = {
        { "pn", required_argument, NULL, 'A' },
        { "br", required_argument, NULL, 'B' },
        { "db", required_argument, NULL, 'C' },
        { "pr", required_argument, NULL, 'D' },
        { "sb", required_argument, NULL, 'E' },
        { "a", required_argument, NULL, 'F' },
        { "fn", required_argument, NULL, 'G' },
        { "eall", no_argument, NULL, 'H' },
        { "esec", no_argument, NULL, 'I' },
        { "v", no_argument, NULL, 'J' },
        { NULL, 0, NULL, 0 }
    };

    while (true) {
        opt = getopt_long(argc, argv, "?mcderj", long_options, NULL);
        if (opt == -1) {
            break;
        }
        switch (opt) {
        case '?':
            m_param.help = true;
            break;
        case 'm':
            m_param.scan = true;
            break;
        case 'c':
            m_param.connect = true;
            break;
        case 'A':
            m_param.port = std::string(optarg);
            break;
        case 'B':
            m_param.baudrate = atoi(optarg);
            break;
        case 'C':
            m_param.databits = atoi(optarg);
            break;
        case 'D':
            if (std::string(optarg) == std::string("NONE")) {
                m_param.parity = 'n';
            } else if (std::string(optarg) == std::string("ODD")) {
                m_param.parity = 'o';
            } else if (std::string(optarg) == std::string("EVEN")) {
                m_param.parity = 'e';
            }
            break;
        case 'E':
            m_param.stopbits = atoi(optarg);
            break;
        case 'd':
            m_param.download = true;
            break;
        case 'F':
            m_param.addr = atoi(optarg);
            break;
        case 'G':
            m_param.filepath = std::string(optarg);
            break;
        case 'H':
            m_param.eall = true;
            break;
        case 'I':
            m_param.esec = true;
            break;
        case 'J':
            m_param.verify = true;
            break;
        case 'e':
            m_param.erase = true;
            break;
        case 'r':
            m_param.reset = true;
            break;
        case 'j':
            m_param.jump = true;
            break;
        default:
            break;
        }
    }

    param = m_param;
}

void ParseInputParam::show_help_info()
{
    std::cout << "Nations command line " << "v1.0.0" << std::endl;
    std::cout << std::endl;
    std::cout << " Usage :" << std::endl;
    std::cout << std::endl;
    std::cout << " NationsCommand [options] [Agrument][[options] [Agrument]...]" << std::endl;
    std::cout << std::endl;
    std::cout << "  -?                   (Show this help)" << std::endl;
    std::cout << "  -m                   (Enum the COM port)" << std::endl;
    std::cout << "  -c                   (Establish connection to the COM port)" << std::endl;
    std::cout << "     --pn  port_nb     : e.g: 1, 2 ..., default 1" << std::endl;
    std::cout << "     --br  baud_rate   : e.g: 115200, 57600 ..., default 115200" << std::endl;
    std::cout << "     --db  data_bits   : value in {5,6,7,8} ..., default 8" << std::endl;
    std::cout << "     --pr  parity      : value in {NONE,ODD,EVEN} ..., default NONE" << std::endl;
    std::cout << "     --sb  stop_bits   : value in {1,1.5,2} ..., default 1" << std::endl;
    std::cout << "  -d                   (Download the content of a file into MCU flash)" << std::endl;
    std::cout << "     --a               : download start address(hex) default 0x08000000" << std::endl;
    std::cout << "     --fn              : full path name (.bin file)" << std::endl;
    std::cout << "     --eall            : erase all pages" << std::endl;
    std::cout << "     --esec            : erase by file size" << std::endl;
    std::cout << "     --v               : verify after download" << std::endl;
    std::cout << "  -e                   (Erasing all pages)" << std::endl;
    std::cout << "  -r                   (Reset the chip)" << std::endl;
    std::cout << "  -j                   (Jump after download)" << std::endl;
}
