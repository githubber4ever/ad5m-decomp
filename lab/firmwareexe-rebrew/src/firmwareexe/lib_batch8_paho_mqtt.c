#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>

/* Binary Log locals (.bss sec26, from 0x6a76d4): trace_destination,
 * lines_written, trace_destination_backup_name, trace_destination_name,
 * trace_callback (+16, written by Log_setTraceCallback @0x38f73c),
 * sametime_count, trace_queue_size, trace_queue, next_index, msg_buf[512].
 * Only slots up to trace_callback are modelled here (index 4). */
static void *s_log_state[5];

/* Binary packet_names: LOCAL OBJECT 64B @0x6a0fe8 (.data sec25),
 * plus GLOBAL HIDDEN MQTTClient_packet_names @0x6a1028. */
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
    rc = pthread_cond_destroy((pthread_cond_t *)((char *)condvar + 48));
    rc = pthread_mutex_destroy(condvar);
    free(condvar);
    return rc;
}
