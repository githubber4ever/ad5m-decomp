#ifndef BUZZER_H
#define BUZZER_H

#include <pthread.h>
#include <queue>
#include <string>

struct Note {
    int freq;
    int duration;
};

class pthread_mutex_locker {
public:
    pthread_mutex_locker(pthread_mutex_t *mutex) : m_mutex(mutex) {
        pthread_mutex_lock(m_mutex);
    }
    ~pthread_mutex_locker() {
        pthread_mutex_unlock(m_mutex);
    }

private:
    pthread_mutex_t *m_mutex;
};

class buzzerPlay {
public:
    enum TuneId {
        TUNE_ERROR = 0,
        TUNE_STARTUP = 1,
        TUNE_PRINT_DONE = 2,
        TUNE_MAKERBOT_TV = 3,
        TUNE_BEETHOVEN_5TH = 4,
        TUNE_FILAMENT_START = 5,
        TUNE_PAUSE = 6,
        TUNE_SAILFISH_STARTUP = 7,
    };

    static buzzerPlay *getInstance(std::string pwmName);
    buzzerPlay(std::string pwmName);
    ~buzzerPlay();

    bool start();
    bool stop();
    int play(TuneId id);

    static const Note *voiceList[];

    std::string exportPath;
    std::string enablePath;
    std::string periodPath;
    std::string dutyPath;
    bool isRunning;
    std::queue<TuneId> tuneQueue;
    pthread_t threadId;
    pthread_mutex_t mutex;
};

void *PlayerThreadHandler(void *arg);

#endif
