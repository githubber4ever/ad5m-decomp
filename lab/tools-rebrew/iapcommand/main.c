#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "hexfile.h"
#include "memmap.h"
#include "stm32.h"

typedef struct {
    char *portName;
    int baudrate;
    char *fileName;
    int unused;
    int verbose;
} Options;

static void printOptions(Options *opt);

static void printUsage(void)
{
    printf("Syntax:  stm32isp [Options] <file> <comport> <baudrate>\n"
           "\n"
           "Example: stm32isp test.hex /dev/ttyS0 115200\n"
           "\n"
           "Options: -verbose          for more information\n");
}

static void parseOptions(int argc, char *argv[], Options *opt)
{
    int i, argIdx = 0;
    int err = 0;

    opt->portName = "/dev/ttyS1";
    opt->fileName = NULL;
    opt->unused = 0;
    opt->verbose = 0;
    opt->baudrate = 115200;

    for (i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            if (strcmp(argv[i], "-verbose") == 0) {
                opt->verbose = 1;
            } else {
                printf("Unknown option: %s\n", argv[i]);
                err = 1;
                break;
            }
        } else {
            switch (argIdx) {
            case 0:
                opt->fileName = argv[i];
                printf("fileName NA: %s\n", argv[i]);
                break;
            case 1:
                opt->portName = argv[i];
                printf("portName: %s\n", argv[i]);
                break;
            case 2:
                sscanf(argv[i], "%d", &opt->baudrate);
                printf("baudrate: %d\n", opt->baudrate);
                break;
            }
            argIdx++;
        }
    }

    if (opt->verbose)
        printOptions(opt);
    if (err) {
        printUsage();
        exit(-1);
    }
}

int main(int argc, char *argv[])
{
    MemMap map;
    Options opt;

    parseOptions(argc, argv, &opt);

    sleep(1);

    int res = stm32Init(opt.portName, opt.baudrate);
    if (res == 6) {
        printf("Update :NA \n");
        if (readHexFile(opt.fileName, &map)) {
            fillPacket(&map);
            stm32Write(&map);
            stm32Close();
            mmapDelete(&map);
            system("touch /root/N32");
            char *cwd = getcwd(NULL, 0);
            char *cmd = (char *)malloc(strlen(cwd) + 10);
            strcpy(cmd, "rm ");
            strcat(cmd, cwd);
            strcat(cmd, "/Update");
            printf("rmmove Update file %s.\n", cmd);
            system(cmd);
            sync();
            printf("STM32iap finished NA.\n");
            return 0;
        } else {
            printf("Can not open file %s.\n", opt.fileName);
            return -1;
        }
    } else if (res == 7) {
        printf("Update :HD \n");
        return 0;
    } else {
        printf("IAPCommand: Can not connect to board.\n");
        return -1;
    }
}

static void printOptions(Options *opt)
{
    printf("Options:\n");
    printf("\tfile name NA:%s\n", opt->fileName);
    printf("\tserial port:%s\n", opt->portName);
    printf("\tbaud rate:%d\n", opt->baudrate);
    if (opt->verbose)
        printf("\tin verbose mode\n");
}
