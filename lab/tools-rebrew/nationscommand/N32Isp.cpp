#include "N32Isp.h"
#include "Gpio.h"

#include <cstdio>
#include <iostream>
#include <unistd.h>

N32Isp::N32Isp()
{
}

N32Isp::~N32Isp()
{
}

void N32Isp::chip_hardware_reset()
{
    gpio_out(205, 0);
    usleep(200000);
    gpio_out(205, 1);
    usleep(200000);
}

void N32Isp::chip_enter_isp_status()
{
    gpio_out(206, 1);
    chip_hardware_reset();
}

int N32Isp::serial_port_scan()
{
    return m_isp.serial_port_scan();
}

int N32Isp::chip_software_reset()
{
    return m_isp.chip_system_reset();
}

int N32Isp::erase_flash_all()
{
    return m_isp.erase_flash_all();
}

int N32Isp::erase_flash_by_file_size(std::string filepath)
{
    return m_isp.erase_flash_by_file_size(filepath);
}

int N32Isp::download_file_to_flash(std::string filepath, unsigned int addr)
{
    return m_isp.download_file_to_flash(filepath, addr);
}

int N32Isp::check_download_file(std::string filepath, unsigned int addr)
{
    return m_isp.check_download_status(filepath, addr);
}

int N32Isp::chip_system_reset()
{
    return m_isp.chip_system_reset();
}

int N32Isp::chip_app_go()
{
    return m_isp.chip_app_go();
}

int N32Isp::disconnected_N32G45X()
{
    gpio_out(206, 0);
    return m_isp.chip_disconnection();
}

int N32Isp::connected_to_N32G45x(std::string port, unsigned int baudrate, unsigned int databits, char parity, unsigned int stopbits)
{
    unsigned int baudrates[8] = {
        baudrate, baudrate, 19200, 19200, 38400, 38400, 115200, 115200
    };
    int ret = 0;

    for (int i = 0; i < 8; i++) {
        chip_enter_isp_status();
        printf("baudrate: %d\n", baudrates[i]);
        ret = m_isp.chip_establish_connection(port, baudrates[i], databits, parity, stopbits);
        if (ret == 0) {
            gpio_out(206, 0);
            printf("Connect the device at baudrate %d\n", baudrates[i]);
            break;
        }
        disconnected_N32G45X();
        sleep(1);
    }

    if (ret < 0) {
        return ret;
    }

    return m_isp.get_chip_info();
}
