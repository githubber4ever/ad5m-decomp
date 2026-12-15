#ifndef N32ISP_H
#define N32ISP_H

#include "ISPCommand.h"
#include <string>

class N32Isp {
public:
    N32Isp();
    ~N32Isp();

    void chip_hardware_reset();
    void chip_enter_isp_status();
    int serial_port_scan();
    int chip_software_reset();
    int erase_flash_all();
    int erase_flash_by_file_size(std::string filepath);
    int download_file_to_flash(std::string filepath, unsigned int addr);
    int check_download_file(std::string filepath, unsigned int addr);
    int chip_system_reset();
    int chip_app_go();
    int disconnected_N32G45X();
    int connected_to_N32G45x(std::string port, unsigned int baudrate, unsigned int databits, char parity, unsigned int stopbits);

private:
    ISPCommand m_isp;
};

#endif
