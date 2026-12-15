#include "N32Isp.h"
#include "ParseInputParam.h"

#include <iostream>

int main(int argc, char* argv[])
{
    N32Isp isp;
    input_param param;
    ParseInputParam parser;

    parser.parse_command_input_paramter(argc, argv, param);

    if (param.help || argc <= 1) {
        parser.show_help_info();
        return 0;
    }

    if (param.scan) {
        isp.serial_port_scan();
        return 0;
    }

    int ret = 0;

    if (param.download && !param.connect) {
        param.connect = true;
    }

    if (param.reset && !param.connect) {
        param.connect = true;
    }

    if (param.jump && !param.connect) {
        param.connect = true;
    }

    if (param.erase && !param.connect) {
        param.connect = true;
    }

    if (param.connect) {
        ret = isp.connected_to_N32G45x(param.port, param.baudrate, param.databits, param.parity, param.stopbits);
        if (ret < 0) {
            isp.disconnected_N32G45X();
            return -1;
        }
    }

    if (param.download) {
        if ((param.eall && param.esec) || (!param.eall && !param.esec)) {
            ret = isp.erase_flash_by_file_size(param.filepath);
            if (ret < 0) {
                isp.disconnected_N32G45X();
                return -1;
            }
        }

        if (param.eall) {
            ret = isp.erase_flash_all();
            if (ret < 0) {
                isp.disconnected_N32G45X();
                return -1;
            }
        }

        if (param.esec) {
            ret = isp.erase_flash_by_file_size(param.filepath);
            if (ret < 0) {
                isp.disconnected_N32G45X();
                return -1;
            }
        }

        ret = isp.download_file_to_flash(param.filepath, 0x08000000);
        if (ret < 0) {
            isp.disconnected_N32G45X();
            return -1;
        }

        if (param.verify) {
            ret = isp.check_download_file(param.filepath, 0x08000000);
            if (ret < 0) {
                isp.disconnected_N32G45X();
                return -1;
            }
        }
    }

    if (!param.download && param.erase) {
        ret = isp.erase_flash_all();
        if (ret < 0) {
            isp.disconnected_N32G45X();
            return -1;
        }
    }

    if (param.reset) {
        ret = isp.chip_system_reset();
        if (ret < 0) {
            isp.disconnected_N32G45X();
            return -1;
        }
    }

    if (param.jump) {
        ret = isp.chip_app_go();
        if (ret < 0) {
            isp.disconnected_N32G45X();
            return -1;
        }
    }

    isp.disconnected_N32G45X();
    return ret;
}
