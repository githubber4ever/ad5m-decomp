#include "Print.h"
#include "Serial.h"

#include <cstdlib>
#include <getopt.h>
#include <iostream>
#include <string>
#include <unistd.h>

bool g_interactive = false;
bool g_printfile = false;
std::string g_gfile;
bool g_repeat = false;
std::string g_gcode;
int g_interval = 1;

int interactive(Serial& serial);
int repeat(Serial& serial, const std::string& gcode);

void usage()
{
    std::cout << "Usage: Dremel3D [option] [parameters]" << std::endl;
    std::cout << "options:" << std::endl;
    std::cout << "\t-h, --help:                show help info" << std::endl;
    std::cout << "\t-i, --interactive :        interactive mode, end with Ctr+D" << std::endl;
    std::cout << "\t-p, --print <gcode file>:  print the gcode file" << std::endl;
    std::cout << "\t-r, --repeat <gcode>:      repeat a gcode command, default interval is 1 second" << std::endl;
    std::cout << "\t--interval <seconds>:      in repeat mode, specify repeating interval (seconds)" << std::endl;
}

int parse_args(int argc, char* argv[])
{
    const char* shortopts;
    int c;
    int idx = 0;
    static struct option longopts[] = {
        { "help", no_argument, 0, 1 },
        { "interactive", no_argument, 0, 2 },
        { "print", required_argument, 0, 3 },
        { "repeat", required_argument, 0, 4 },
        { "interval", required_argument, 0, 5 },
        { 0, 0, 0, 0 }
    };

    shortopts = "hip:r:";

    while (true) {
        c = getopt_long(argc, argv, shortopts, longopts, &idx);
        if (c == -1) {
            break;
        }

        switch (c) {
        case 1:
        case 'h':
            usage();
            exit(0);
        case 2:
        case 'i':
            g_interactive = true;
            break;
        case 3:
        case 'p':
            if (optarg != NULL) {
                g_printfile = true;
                g_gfile = optarg;
            }
            break;
        case 4:
        case 'r':
            if (optarg != NULL) {
                g_repeat = true;
                g_gcode = optarg;
            }
            break;
        case 5:
            if (optarg != NULL) {
                g_interval = atoi(optarg);
                if (g_interval == 0) {
                    std::cout << "invalid interval: " << g_interval << std::endl
                              << "interval will be set as 1 second" << std::endl;
                    g_interval = 1;
                }
            }
            break;
        default:
            break;
        }
    }

    return 0;
}

int main(int argc, char* argv[])
{
    parse_args(argc, argv);

    Serial serial("/dev/ttyUSB0");
    if (serial.open() < 0) {
        std::cout << serial.errmsg() << std::endl;
        return -1;
    }

    if (g_interactive) {
        return interactive(serial);
    } else if (g_printfile) {
        return print(serial, g_gfile);
    } else if (g_repeat) {
        return repeat(serial, g_gcode);
    }

    return 0;
}

int interactive(Serial& serial)
{
    int n;
    std::string gcode;
    std::string res;

    std::cout << "Input gcode ('q' to quit): ";
    while (std::getline(std::cin, gcode)) {
        if (gcode == "q") {
            return 0;
        }

        n = serial.send(gcode);
        if (n < 0) {
            std::cout << serial.errmsg() << std::endl;
            return -1;
        }

        n = serial.recv(res);
        if (n < 0) {
            std::cout << serial.errmsg() << std::endl;
            return -1;
        }

        std::cout << "Input gcode ('q' to quit): ";
    }

    return 0;
}

int repeat(Serial& serial, const std::string& gcode)
{
    int n;
    std::string unused_str;
    std::string res;

    while (true) {
        n = serial.send(gcode);
        if (n < 0) {
            std::cout << serial.errmsg() << std::endl;
            return -1;
        }

        n = serial.recv(res);
        if (n < 0) {
            std::cout << serial.errmsg() << std::endl;
            return -1;
        }

        std::cout << "'Ctrl-C' to quit" << std::endl;
        sleep(g_interval);
    }
}
