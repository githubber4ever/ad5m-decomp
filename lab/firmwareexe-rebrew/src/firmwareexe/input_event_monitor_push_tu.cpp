// Draft for 0x00186a84 (_Z17inputEventMonitorPv)
#include <errno.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <map>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

#include "classes/Scanner.h"

static const char *__attribute__((used)) s_rodata_anchor_iem() { return __func__; }

void *inputEventMonitor(void *arg) {
    Scanner *scanner = (Scanner *)arg;
    qCritical() << "../source/UI/scanner.cpp" << __func__;
    QString str("");
    while (true) {
        do {
            const ssize_t ret = read(scanner->m_fd, &scanner->m_event, sizeof(scanner->m_event));
            if (ret <= 0) {
                printf("ret = %d, (%s)\n", static_cast<int>(ret), strerror(errno));
                pthread_exit(nullptr);
            }
        } while (scanner->m_event.type != 1 || scanner->m_event.code > 256
                 || scanner->m_event.value == 0);
        const uint16_t code = scanner->m_event.code;
        if (code == 28) {
            qDebug() << "../source/UI/scanner.cpp" << __func__ << "1 code=" << str;
            scanner->emitInputEvent(str);
            QString::fromAscii("").swap(str);
            continue;
        }
        const auto it = scanner->m_keymap.find(static_cast<signed char>(code));
        if (it != scanner->m_keymap.end()) {
            str.append(QChar::fromAscii(it->second));
            qDebug() << "input char: " << it->second;
        }
    }
}
