#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

extern int pthread_cond_destroy(void *cond);
extern int pthread_mutex_destroy(void *mutex);

static void *s_log_state[8];

static const char *const packet_names[] = {
    "RESERVED", "CONNECT", "CONNACK", "PUBLISH", "PUBACK", "PUBREC", "PUBREL",
    "PUBCOMP", "SUBSCRIBE", "SUBACK", "UNSUBSCRIBE", "UNSUBACK", "PINGREQ",
    "PINGRESP", "DISCONNECT", "AUTH"
};

// ADDRESS: FIRMWAREEXE 0x0038f73c
void Log_setTraceCallback(void *callback)
{
    s_log_state[4] = callback;
}

// ADDRESS: FIRMWAREEXE 0x0038b3dc
const char *MQTTPacket_name(int ptype)
{
    return ((unsigned int)ptype <= 15) ? packet_names[ptype] : "UNKNOWN";
}

// ADDRESS: FIRMWAREEXE 0x00391310
int Thread_destroy_cond(void *condvar)
{
    int rc = 0;
    rc = pthread_cond_destroy((char *)condvar + 48);
    rc = pthread_mutex_destroy(condvar);
    free(condvar);
    return rc;
}
