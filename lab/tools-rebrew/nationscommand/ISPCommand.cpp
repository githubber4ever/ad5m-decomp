#include "ISPCommand.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <sys/stat.h>
#include <unistd.h>

ISPCommand::ISPCommand()
{
}

ISPCommand::~ISPCommand()
{
}

int ISPCommand::serial_port_scan()
{
    return m_serial.check_serial();
}

int ISPCommand::chip_disconnection()
{
    return m_serial.close_serial();
}

void uchar_to_uint32(unsigned char* src, int len, unsigned int* dst)
{
    int idx = 0;
    for (int i = 0; i < len; i += 4) {
        dst[idx++] = ((unsigned int)src[i + 3] << 24) |
                     ((unsigned int)src[i + 2] << 16) |
                     ((unsigned int)src[i + 1] << 8) |
                     (unsigned int)src[i];
    }
}

unsigned int stm32crc(unsigned int* ptr, int len)
{
    unsigned int xbit;
    unsigned int data;
    unsigned int crc = 0xFFFFFFFF;
    const unsigned int polynomial = 0x04C11DB7;

    while (len--) {
        xbit = 1U << 31;
        data = *ptr++;
        for (int bits = 0; bits < 32; bits++) {
            if (crc & 0x80000000) {
                crc <<= 1;
                crc ^= polynomial;
            } else {
                crc <<= 1;
            }
            if (data & xbit) {
                crc ^= polynomial;
            }
            xbit >>= 1;
        }
    }
    return crc;
}

unsigned int ISPCommand::crc32(unsigned char* data, unsigned int len)
{
    unsigned int* buf = new unsigned int[len / 4];
    memset(buf, 0, len / 4);
    uchar_to_uint32(data, len, buf);
    unsigned int crc = stm32crc(buf, len / 4);
    delete[] buf;
    return crc;
}

int ISPCommand::packaged_data(struct master_send_master_instruction& inst, unsigned int& out_len)
{
    memset(m_buf, 0, sizeof(m_buf));
    m_buf[0] = inst.head[0];
    m_buf[1] = inst.head[1];
    m_buf[2] = inst.cmd1;
    m_buf[3] = inst.cmd2;
    m_buf[4] = inst.len_lo;
    m_buf[5] = inst.len_hi;
    m_buf[6] = inst.param[0];
    m_buf[7] = inst.param[1];
    m_buf[8] = inst.param[2];
    m_buf[9] = inst.param[3];

    unsigned int data_len = inst.len_lo + ((unsigned int)inst.len_hi << 8);
    int idx = 10;
    if (data_len != 0) {
        memcpy(m_buf + 10, inst.data, data_len);
        idx += data_len;
    }

    unsigned char xor_val = data_xor(m_buf, idx);
    m_buf[idx] = xor_val;
    inst.xor_val = xor_val;
    out_len = idx + 1;
    return 0;
}

unsigned char ISPCommand::data_xor(unsigned char* data, unsigned int len)
{
    unsigned char i = 0;
    unsigned char res = 0;
    for (i = 0; i < len; i++) {
        res ^= data[i];
    }
    return res;
}

int ISPCommand::master_receive_slave_response(struct master_receive_slave_response& resp)
{
    memset(m_buf, 0, sizeof(m_buf));
    int ret = m_serial.serial_recv(m_buf, 6);
    if (ret < 0) {
        return ret;
    }

    resp.head[0] = m_buf[0];
    resp.head[1] = m_buf[1];
    resp.cmd1 = m_buf[2];
    resp.cmd2 = m_buf[3];
    resp.len_lo = m_buf[4];
    resp.len_hi = m_buf[5];

    int data_len = m_buf[4] + (m_buf[5] << 8);
    ret = m_serial.serial_recv(m_buf + 6, data_len + 3);
    if (ret < 0) {
        return ret;
    }

    resp.data = m_buf + 6;
    resp.cr1 = m_buf[6 + data_len];
    resp.cr2 = m_buf[7 + data_len];
    resp.xor_val = m_buf[8 + data_len];

    unsigned char xor_val = data_xor(m_buf, data_len + 8);
    if (resp.xor_val != xor_val) {
        std::cout << "xor error." << std::endl;
    }

    return 0;
}

int ISPCommand::master_send_master_instruction(unsigned char cmd1, unsigned char cmd2, unsigned char* param, unsigned char* data, unsigned int len)
{
    struct master_send_master_instruction inst;
    unsigned int out_len;
    unsigned char p0 = 0, p1 = 0, p2 = 0, p3 = 0;

    if (param != NULL) {
        p0 = param[0];
        p1 = param[1];
        p2 = param[2];
        p3 = param[3];
    }

    inst.head[0] = 0xAA;
    inst.head[1] = 0x55;
    inst.cmd1 = cmd1;
    inst.cmd2 = cmd2;
    inst.len_lo = len & 0xFF;
    inst.len_hi = (len & 0xFF00) >> 8;
    inst.param[0] = p0;
    inst.param[1] = p1;
    inst.param[2] = p2;
    inst.param[3] = p3;
    inst.data = data;

    packaged_data(inst, out_len);
    return m_serial.serial_send(m_buf, out_len);
}

int ISPCommand::chip_system_reset()
{
    struct master_receive_slave_response resp;
    std::cout << "Reset chip ...\n" << std::endl;

    int ret = master_send_master_instruction(0x50, 0x00, NULL, NULL, 0);
    if (ret < 0) {
        std::cout << "master send master instruction error!" << std::endl;
        return ret;
    }

    ret = master_receive_slave_response(resp);
    if (ret < 0) {
        std::cout << "master receive slave response error!" << std::endl;
        return ret;
    }

    if (resp.cr1 == 0xA0 && resp.cr2 == 0x00) {
        std::cout << "Reset chip\n" << std::endl;
        return ret;
    }

    printf("\ncr1:%#X cr2:%#X\n", resp.cr1, resp.cr2);
    if (resp.cr1 == 0xB0 && resp.cr2 == 0x00) {
        return -1;
    }
    return ret;
}

int ISPCommand::chip_app_go()
{
    struct master_receive_slave_response resp;
    std::cout << "Jump chip ...\n" << std::endl;

    int ret = master_send_master_instruction(0x51, 0x00, NULL, NULL, 0);
    if (ret < 0) {
        std::cout << "master send master instruction error!" << std::endl;
        return ret;
    }

    ret = master_receive_slave_response(resp);
    if (ret < 0) {
        std::cout << "master receive slave response error!" << std::endl;
        return ret;
    }

    if (resp.cr1 == 0xA0 && resp.cr2 == 0x00) {
        std::cout << "Jump chip\n" << std::endl;
        return ret;
    }

    printf("\ncr1:%#X cr2:%#X\n", resp.cr1, resp.cr2);
    if (resp.cr1 == 0xB0 && resp.cr2 == 0x00) {
        return -1;
    }
    return ret;
}

int ISPCommand::get_chip_info()
{
    struct master_receive_slave_response resp;
    std::cout << "Get chip information ..." << std::endl << std::endl;

    int ret = master_send_master_instruction(0x10, 0x00, NULL, NULL, 0);
    if (ret < 0) {
        std::cout << "master send master instruction error!" << std::endl;
        return ret;
    }

    ret = master_receive_slave_response(resp);
    if (ret < 0) {
        std::cout << "master receive slave response error!" << std::endl;
        return ret;
    }

    if (resp.cr1 == 0xA0 && resp.cr2 == 0x00) {
        printf("BOOT Command Version:V:%x\n", resp.data[1]);
        printf("BOOT SubVersion:V%x\n", resp.data[2]);
        printf("UCID:%#x", resp.data[3]);
        for (int i = 4; i < 19; i++) {
            printf("%x", resp.data[i]);
        }
        printf("\nUID:%#x", resp.data[19]);
        for (int i = 20; i < 31; i++) {
            printf("%x", resp.data[i]);
        }
        printf("\n\n");
    } else {
        std::cout << std::hex << resp.cr1 << std::endl;
        std::cout << std::hex << resp.cr2 << std::endl;
    }

    std::cout << "Get chip information\n" << std::endl;
    return ret;
}

int ISPCommand::establish_connection(std::string port, unsigned int baudrate, unsigned int databits, char parity, unsigned int stopbits)
{
    std::cout << "Connect device ...\n" << std::endl;
    return m_serial.open_serial(port, baudrate, databits, parity, stopbits);
}

int ISPCommand::chip_establish_connection(std::string port, unsigned int baudrate, unsigned int databits, char parity, unsigned int stopbits)
{
    if (establish_connection(port, baudrate, databits, parity, stopbits) < 0) {
        return -1;
    }
    return 0;
}

int ISPCommand::erase_flash(unsigned int start_addr, unsigned int end_addr)
{
    struct master_receive_slave_response resp;
    unsigned char param[4];

    std::cout << "Erease all pages ...\n" << std::endl;

    if (end_addr > 0x08080000) {
        return -1;
    }
    if (end_addr < start_addr) {
        return -1;
    }
    if (start_addr < 0x08000000) {
        return -1;
    }

    unsigned int start_page = (start_addr - 0x08000000) / 2048;
    unsigned int page_num = (end_addr - start_page) / 2048 + 1;
    unsigned char lo, hi;
    if (page_num > 256) {
        lo = 0;
        hi = 1;
    } else {
        lo = page_num & 0xFF;
        hi = (page_num & 0xFF00) >> 8;
    }
    param[0] = 0;
    param[1] = 0;
    param[2] = lo;
    param[3] = hi;

    int ret = master_send_master_instruction(0x30, 0x00, param, NULL, 0);
    if (ret < 0) {
        std::cout << "master send master instruction error!" << std::endl;
        return ret;
    }

    ret = master_receive_slave_response(resp);
    if (ret < 0) {
        std::cout << "master receive slave response error!" << std::endl;
        return ret;
    }

    if (resp.cr1 == 0xA0 && resp.cr2 == 0x00) {
        std::cout << "Erease all pages\n" << std::endl;
        return ret;
    }

    printf("\ncr1:%#X cr2:%#X\n", resp.cr1, resp.cr2);
    switch (resp.cr2) {
    case 0x00:
        std::cout << "return failure" << std::endl;
        break;
    case 0x30:
        std::cout << "Erase FLASH page protected by RDP" << std::endl;
        break;
    case 0x31:
        std::cout << "Erase FLASH page protected by WRP" << std::endl;
        break;
    case 0x34:
        std::cout << "Erase FLASH address range out of range" << std::endl;
        break;
    case 0x37:
        std::cout << "Failed to erase FLASH" << std::endl;
        break;
    case 0x3F:
        std::cout << "Failed to update management information" << std::endl;
        break;
    default:
        break;
    }

    return -1;
}

int ISPCommand::erase_flash_all()
{
    return erase_flash(0x08000000, 0x08080000);
}

int ISPCommand::erase_flash_by_file_size(std::string filepath)
{
    struct stat st;

    if (access(filepath.c_str(), F_OK) < 0) {
        std::cout << "no find file:" << filepath << std::endl;
        return -1;
    }

    if (stat(filepath.c_str(), &st) < 0) {
        return -1;
    }

    return erase_flash(0x08000000, 0x08000000 + st.st_size);
}

int ISPCommand::flash_download(unsigned int addr, unsigned char* data, unsigned int len)
{
    struct master_receive_slave_response resp;
    unsigned char param[4];
    unsigned char buf[256];

    memset(buf, 0, sizeof(buf));
    param[0] = addr & 0xFF;
    param[1] = (addr & 0xFF00) >> 8;
    param[2] = (addr & 0xFF0000) >> 16;
    param[3] = (addr & 0xFF000000) >> 24;

    memcpy(buf + 16, data, len);
    if ((len % 16) != 0) {
        printf("data_len: %d\n", len);
        len = (len & ~15U) + 16;
        printf("data_len: %d\n", len);
    }

    unsigned int crc = crc32(buf + 16, len);
    buf[16 + len] = crc & 0xFF;
    buf[17 + len] = (crc & 0xFF00) >> 8;
    buf[18 + len] = (crc & 0xFF0000) >> 16;
    buf[19 + len] = (crc & 0xFF000000) >> 24;

    int ret = master_send_master_instruction(0x31, 0x00, param, buf, len + 20);
    if (ret < 0) {
        std::cout << "master send master instruction error!" << std::endl;
        return ret;
    }

    ret = master_receive_slave_response(resp);
    if (ret < 0) {
        std::cout << "master receive slave response error!" << std::endl;
        return ret;
    }

    if (resp.cr1 == 0xA0 && resp.cr2 == 0x00) {
        return ret;
    }

    printf("\ncr1:%#X cr2:%#X\n", resp.cr1, resp.cr2);
    switch (resp.cr2) {
    case 0x00:
        std::cout << "return failure" << std::endl;
        break;
    case 0x30:
        std::cout << "Download FLASH address protected by RDP" << std::endl;
        break;
    case 0x31:
        std::cout << "Download FLASH address protected by WRP" << std::endl;
        break;
    case 0x34:
        std::cout << "Download FLASH address range out of range" << std::endl;
        break;
    case 0x35:
        std::cout << "Download FLASH starting address is not 16-byte aligned" << std::endl;
        break;
    case 0x36:
        std::cout << "Download FLASH data length is not a multiple of 16" << std::endl;
        break;
    case 0x37:
        std::cout << "Program FLASH failure!" << std::endl;
        break;
    default:
        break;
    }

    return -1;
}

int ISPCommand::download_file_to_flash(std::string filepath, unsigned int addr)
{
    unsigned char buf[128];

    std::cout << "Download ...\n" << std::endl;

    if (access(filepath.c_str(), F_OK) < 0) {
        std::cout << "no find file:" << filepath << std::endl;
        return -1;
    }

    int fd = open(filepath.c_str(), O_RDONLY);
    if (fd < 0) {
        std::cout << "open " << filepath << " error." << std::endl;
        return -1;
    }

    while (true) {
        memset(buf, 0, sizeof(buf));
        int n = read(fd, buf, sizeof(buf));
        if (n < 0) {
            std::cout << "read file error." << std::endl;
            close(fd);
            return -1;
        }
        if (n == 0) {
            break;
        }
        if (flash_download(addr, buf, n) < 0) {
            close(fd);
            return -1;
        }
        if (n < 128) {
            break;
        }
        addr += n;
    }

    std::cout << "Download\n" << std::endl;
    close(fd);
    return 0;
}

int ISPCommand::data_crc_check(unsigned int addr, unsigned int len, unsigned int crc)
{
    struct master_receive_slave_response resp;
    unsigned char param[4];
    unsigned char buf[32];
    memset(buf, 0, sizeof(buf));

    param[0] = crc & 0xFF;
    param[1] = (crc & 0xFF00) >> 8;
    param[2] = (crc & 0xFF0000) >> 16;
    param[3] = (crc & 0xFF000000) >> 24;

    buf[16] = addr & 0xFF;
    buf[17] = (addr & 0xFF00) >> 8;
    buf[18] = (addr & 0xFF0000) >> 16;
    buf[19] = (addr & 0xFF000000) >> 24;

    buf[20] = len & 0xFF;
    buf[21] = (len & 0xFF00) >> 8;
    buf[22] = (len & 0xFF0000) >> 16;
    buf[23] = (len & 0xFF000000) >> 24;

    int ret = master_send_master_instruction(0x32, 0x00, param, buf, 24);
    if (ret < 0) {
        std::cout << "master send master instruction error!" << std::endl;
        return ret;
    }

    ret = master_receive_slave_response(resp);
    if (ret < 0) {
        std::cout << "master receive slave response error!" << std::endl;
        return ret;
    }

    if (resp.cr1 == 0xA0 && resp.cr2 == 0x00) {
        std::cout << "Chip verification succeeded\n" << std::endl;
        return ret;
    }

    printf("\ncr1:%#X cr2:%#X\n", resp.cr1, resp.cr2);
    switch (resp.cr2) {
    case 0x00:
        std::cout << "return failure" << std::endl;
        break;
    case 0x34:
        std::cout << "CRC check FLASH address range out of range" << std::endl;
        break;
    case 0x35:
        std::cout << "CRC check address is not aligned with 16 bytes" << std::endl;
        break;
    case 0x36:
        std::cout << "The CRC check length is not a multiple of 16, or the length is less than 2KB " << std::endl;
        break;
    case 0x38:
        std::cout << "CRC check failed" << std::endl;
        break;
    default:
        break;
    }

    return -1;
}

int ISPCommand::check_download_status(std::string filepath, unsigned int addr)
{
    struct stat st;
    if (stat(filepath.c_str(), &st) < 0) {
        return -1;
    }

    unsigned int file_size = st.st_size;
    unsigned int aligned_size = (file_size % 16) ? ((file_size & ~15U) + 16) : file_size;

    unsigned char* buf = (unsigned char*)malloc(aligned_size);
    if (buf == NULL) {
        std::cout << "no memory" << std::endl;
        return -1;
    }
    memset(buf, 0, aligned_size);

    int fd = open(filepath.c_str(), O_RDONLY);
    if (fd < 0) {
        std::cout << "open " << filepath << " error." << std::endl;
        return -1;
    }

    unsigned int left = file_size;
    unsigned char* p = buf;
    while (left > 0) {
        int n = read(fd, p, left);
        if (n < 0) {
            close(fd);
            free(buf);
            return -1;
        }
        if (n == 0) {
            break;
        }
        left -= n;
        p += n;
    }
    close(fd);

    unsigned int crc = crc32(buf, aligned_size);
    int ret = data_crc_check(addr, aligned_size, crc);
    free(buf);
    if (ret < 0) {
        return -1;
    }
    return 0;
}
