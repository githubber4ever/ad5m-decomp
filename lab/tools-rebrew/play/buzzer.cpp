#include "buzzer.h"

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static const Note tune_error[] = {
    {117, 200}, {466, 200}, {0, 200}, {117, 200},
    {466, 200}, {0, 200}, {2217, 440}, {0, 0},
};
static const Note tune_startup[] = {
    {3520, 288}, {0, 188}, {4435, 188}, {0, 188},
    {4699, 433}, {0, 0},
};
static const Note tune_print_done[] = {
    {880, 188}, {0, 188}, {1760, 188}, {0, 188},
    {1976, 188}, {0, 188}, {2093, 188}, {2217, 188},
    {0, 188}, {3520, 333}, {0, 0},
};
static const Note tune_makerbot_tv[] = {
    {3520, 200}, {0, 20}, {3520, 200}, {0, 20},
    {3729, 400}, {0, 20}, {4186, 400}, {0, 20},
    {3520, 800}, {0, 0},
};
static const Note tune_beethoven_5th[] = {
    {1480, 200}, {0, 20}, {1480, 200}, {0, 20},
    {1480, 200}, {0, 20}, {1245, 1200}, {0, 20},
    {1397, 200}, {0, 20}, {1397, 200}, {0, 20},
    {1397, 200}, {0, 20}, {1175, 1200}, {0, 0},
};
static const Note tune_filament_start[] = {
    {880, 400}, {0, 20}, {1109, 200}, {0, 20},
    {1319, 200}, {0, 20}, {880, 400}, {0, 0},
};
static const Note tune_pause[] = {
    {3520, 200}, {0, 20}, {3520, 200}, {0, 20},
    {4186, 200}, {0, 20}, {3520, 400}, {0, 0},
};
static const Note tune_sailfish_startup[] = {
    {1047, 1000}, {1047, 200}, {0, 220}, {1319, 100},
    {0, 120}, {1397, 200}, {0, 220}, {1568, 100},
    {0, 120}, {1760, 200}, {0, 220}, {1568, 200},
    {0, 220}, {1568, 200}, {0, 220}, {2093, 200},
    {0, 0},
};

const Note *buzzerPlay::voiceList[] = {
    tune_error,
    tune_startup,
    tune_print_done,
    tune_makerbot_tv,
    tune_beethoven_5th,
    tune_filament_start,
    tune_pause,
    tune_sailfish_startup,
    NULL,
};

buzzerPlay *buzzerPlay::getInstance(std::string pwmName)
{
    static buzzerPlay *buzzer = NULL;
    if (buzzer == NULL) {
        if (buzzer == NULL) {
            buzzer = new buzzerPlay(pwmName);
        }
    }
    return buzzer;
}

buzzerPlay::buzzerPlay(std::string pwmName)
    : isRunning(false), threadId(0)
{
    pthread_mutex_init(&mutex, NULL);
    if (pwmName == "pwm6") {
        exportPath = "/sys/class/pwm/pwmchip0/export";
        enablePath = "/sys/class/pwm/pwmchip0/pwm6/enable";
        periodPath = "/sys/class/pwm/pwmchip0/pwm6/period";
        dutyPath = "/sys/class/pwm/pwmchip0/pwm6/duty_cycle";
    } else if (pwmName == "pwm1") {
        exportPath = "/sys/class/pwm/pwmchip1/export";
        enablePath = "/sys/class/pwm/pwmchip1/pwm1/enable";
        periodPath = "/sys/class/pwm/pwmchip1/pwm1/period";
        dutyPath = "/sys/class/pwm/pwmchip1/pwm1/duty_cycle";
    } else if (pwmName == "pwm2") {
        exportPath = "/sys/class/pwm/pwmchip2/export";
        enablePath = "/sys/class/pwm/pwmchip2/pwm2/enable";
        periodPath = "/sys/class/pwm/pwmchip2/pwm2/period";
        dutyPath = "/sys/class/pwm/pwmchip2/pwm2/duty_cycle";
    } else if (pwmName == "pwm3") {
        exportPath = "/sys/class/pwm/pwmchip3/export";
        enablePath = "/sys/class/pwm/pwmchip3/pwm3/enable";
        periodPath = "/sys/class/pwm/pwmchip3/pwm3/period";
        dutyPath = "/sys/class/pwm/pwmchip3/pwm3/duty_cycle";
    }
}

buzzerPlay::~buzzerPlay()
{
}

bool buzzerPlay::start()
{
    if (isRunning)
        return true;
    if (pthread_create(&threadId, NULL, PlayerThreadHandler, this) != 0)
        return false;
    isRunning = true;
    return true;
}

bool buzzerPlay::stop()
{
    pthread_mutex_locker lock(&mutex);
    while (tuneQueue.size() != 0) {
        tuneQueue.pop();
    }
    if (isRunning) {
        isRunning = false;
        buzzerPlay *self = this;
        int fd = open(self->enablePath.c_str(), O_RDWR);
        write(fd, "0", 1);
        pthread_cancel(threadId);
    }
    return true;
}

int buzzerPlay::play(TuneId id)
{
    pthread_mutex_locker lock(&mutex);
    tuneQueue.push(id);
    return 0;
}

void *PlayerThreadHandler(void *arg)
{
    buzzerPlay *buzzer = (buzzerPlay *)arg;
    int enableFd = -1;
    int dutyFd = -1;
    int periodFd = -1;
    int exportFd = -1;
    const Note *tune = NULL;
    char buf[100];

    exportFd = open(buzzer->exportPath.c_str(), O_WRONLY);
    write(exportFd, "6", 1);
    close(exportFd);

    enableFd = open(buzzer->enablePath.c_str(), O_RDWR);
    if (enableFd < 0) {
        fprintf(stderr, "enable fd open failed\n");
        close(enableFd);
        goto err;
    }

    periodFd = open(buzzer->periodPath.c_str(), O_RDWR);
    if (periodFd < 0) {
        fprintf(stderr, "period  fd open failed\n");
        close(periodFd);
        goto err;
    }

    dutyFd = open(buzzer->dutyPath.c_str(), O_RDWR);
    if (dutyFd < 0) {
        fprintf(stderr, "Duty fd open failed\n");
        close(dutyFd);
        goto err;
    }

    while (1) {
        pthread_testcancel();
        usleep(200000);
        {
            pthread_mutex_locker lock(&buzzer->mutex);
            if (!buzzer->isRunning) {
                break;
            }
            if (buzzer->tuneQueue.size() == 0) {
                continue;
            }
            buzzerPlay::TuneId id = buzzer->tuneQueue.front();
            tune = buzzerPlay::voiceList[id];
            buzzer->tuneQueue.pop();
        }
        if (tune != NULL) {
            for (int i = 0; tune[i].freq != 0 || tune[i].duration != 0; i++) {
                if (tune[i].freq > 0) {
                    int period = 1000000000 / tune[i].freq;
                    int duty = period / 2;
                    sprintf(buf, "%d", period);
                    int len = strlen(buf);
                    write(periodFd, buf, len);
                    sprintf(buf, "%d", duty);
                    len = strlen(buf);
                    write(dutyFd, buf, len);
                    write(enableFd, "1", 1);
                    usleep(tune[i].duration * 1000);
                    write(enableFd, "0", 1);
                } else {
                    usleep(tune[i].duration * 1000);
                }
            }
        }
    }

    close(dutyFd);
    close(periodFd);
    close(enableFd);
    return NULL;

err:
    {
        pthread_mutex_locker lock(&buzzer->mutex);
        buzzer->isRunning = false;
        close(dutyFd);
        close(periodFd);
        close(enableFd);
    }
    return (void *)-1;
}
