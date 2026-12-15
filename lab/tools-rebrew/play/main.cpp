#include "buzzer.h"

#include <unistd.h>

int main(int argc, char *argv[])
{
    buzzerPlay *buzzer = buzzerPlay::getInstance("pwm6");
    buzzer->start();
    buzzer->play(buzzerPlay::TUNE_SAILFISH_STARTUP);
    sleep(4);
    return 0;
}
