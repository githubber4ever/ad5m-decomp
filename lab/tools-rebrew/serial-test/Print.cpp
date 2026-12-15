#include "Print.h"

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>

struct GcodeHeader {
    char reserved[24];
    unsigned int gcode_start;
    char rest[32];
};

static int parse_result(const std::string& res, int& buf);
static int wait_buf(Serial& serial);

int print(Serial& serial, const std::string& gfile)
{
    int n;
    std::ifstream ifs;
    std::string line;
    std::string res;
    int buf;
    GcodeHeader hdr;
    int ret = 0;

    ifs.open(gfile.c_str(), std::ios::binary);
    if (!ifs) {
        std::cout << "Open gcode file failed: " << strerror(errno) << std::endl;
        return -1;
    }

    ifs.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    ifs.close();

    ifs.open(gfile.c_str());
    if (!ifs) {
        std::cout << "Open gcode file failed: " << strerror(errno) << std::endl;
        return -1;
    }

    ifs.seekg(hdr.gcode_start, std::ios::beg);

    while (std::getline(ifs, line)) {
        n = serial.send(line);
        if (n < 0) {
            std::cout << serial.errmsg() << std::endl;
            ret = -1;
            break;
        }

        n = serial.recv(res);
        if (n < 0) {
            std::cout << serial.errmsg() << std::endl;
            ret = -1;
            break;
        }

        n = parse_result(res, buf);
        if (n < 0) {
            std::cout << "Unknown result: " << res << std::endl;
            break;
        }

        if (buf == 0) {
            wait_buf(serial);
        }
    }

    ifs.close();
    return ret;
}

static int parse_result(const std::string& res, int& buf)
{
    size_t pos = 0;
    pos = res.find_first_of("0123456789");
    if (pos == std::string::npos) {
        return -1;
    }

    buf = atoi(res.substr(pos).c_str());
    return 0;
}

static int wait_buf(Serial& serial)
{
    int n;
    std::string res;
    int buf = 0;

    while (buf == 0) {
        n = serial.recv(res);
        if (n < 0) {
            std::cout << serial.errmsg() << std::endl;
            return -1;
        }

        n = parse_result(res, buf);
        if (n < 0) {
            std::cout << "Unknown result: " << res << std::endl;
            return -1;
        }
    }

    return 0;
}
