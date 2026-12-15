#ifndef ISPCOMMAND_H
#define ISPCOMMAND_H

#include "Serial.h"
#include <string>

struct master_send_master_instruction {
    unsigned char head[2];
    unsigned char pad[2];
    unsigned char cmd1;
    unsigned char cmd2;
    unsigned char len_lo;
    unsigned char len_hi;
    unsigned char param[4];
    unsigned char* data;
    unsigned char xor_val;
};

struct master_receive_slave_response {
    unsigned char head[2];
    unsigned char pad[2];
    unsigned char cmd1;
    unsigned char cmd2;
    unsigned char len_lo;
    unsigned char len_hi;
    unsigned char* data;
    unsigned char cr1;
    unsigned char cr2;
    unsigned char pad2[2];
    unsigned char xor_val;
};

void uchar_to_uint32(unsigned char* src, int len, unsigned int* dst);
unsigned int stm32crc(unsigned int* ptr, int len);

class ISPCommand {
public:
    ISPCommand();
    ~ISPCommand();

    int serial_port_scan();
    int chip_disconnection();
    unsigned int crc32(unsigned char* data, unsigned int len);
    int packaged_data(master_send_master_instruction& inst, unsigned int& out_len);
    unsigned char data_xor(unsigned char* data, unsigned int len);
    int master_receive_slave_response(struct master_receive_slave_response& resp);
    int master_send_master_instruction(unsigned char cmd1, unsigned char cmd2, unsigned char* param, unsigned char* data, unsigned int len);
    int chip_system_reset();
    int chip_app_go();
    int get_chip_info();
    int establish_connection(std::string port, unsigned int baudrate, unsigned int databits, char parity, unsigned int stopbits);
    int chip_establish_connection(std::string port, unsigned int baudrate, unsigned int databits, char parity, unsigned int stopbits);
    int erase_flash(unsigned int start_addr, unsigned int end_addr);
    int erase_flash_all();
    int erase_flash_by_file_size(std::string filepath);
    int flash_download(unsigned int addr, unsigned char* data, unsigned int len);
    int download_file_to_flash(std::string filepath, unsigned int addr);
    int data_crc_check(unsigned int addr, unsigned int len, unsigned int crc);
    int check_download_status(std::string filepath, unsigned int addr);

private:
    Serial m_serial;
    unsigned char m_buf[512];
};

#endif
