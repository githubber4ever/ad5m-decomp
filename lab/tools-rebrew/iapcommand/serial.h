#ifndef SERIAL_H
#define SERIAL_H

int serialOpen(const char *port, unsigned int baudrate, int databits, unsigned char parity, int stopbits);
int serialFlush(int fd);
int serialClose(int fd);
int serialWrite(int fd, const void *buf, int len);
int serialRead(int fd, void *buf, int len);

#endif
