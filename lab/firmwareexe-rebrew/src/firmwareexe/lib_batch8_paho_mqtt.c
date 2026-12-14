#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
/* TU boundary (consolidation review): LIBRARY remainder, three
 * distinct upstream TUs, not one original TU. Verified in
 * firmwareExe .symtab (STT_FILE locals + nm -S): MQTTPacket_name
 * 0x38b3dc (0x1c B, MQTTPacket.c; neighbours MQTTPacket_ack
 * 0x38b2ac / MQTTPacket_Factory 0x38b3f8), Log_setTraceCallback
 * 0x38f73c (0xc B, Log.c; neighbours Log_initialize 0x38f36c /
 * Log_setTraceLevel 0x38f748), Thread_destroy_cond 0x391310
 * (0x1c B, Thread.c; neighbours Thread_wait_cond 0x391250 /
 * MQTTProtocol_addressPort 0x39132c). No cross-file merge is
 * VA-contiguous; all three rows share -O2 -fPIC here (upstream
 * paho-mqtt-c 1.3.13 is -O3 -DNDEBUG -fPIC). Do not merge -O0
 * ffsdk or C++ batch bodies here. */

/* Binary Log locals (.bss sec26, from 0x6a76d4): trace_destination,
 * lines_written, trace_destination_backup_name, trace_destination_name,
 * trace_callback (+16, written by Log_setTraceCallback @0x38f73c),
 * sametime_count, trace_queue_size, trace_queue, next_index, msg_buf[512].
 * Only slots up to trace_callback are modelled here (index 4). The
 * signedness split matches the .symtab OBJECT entries (4B each):
 * trace_destination is FILE* (Log.c enum), lines_written /
 * sametime_count / trace_queue_size / next_index are int/unsigned,
 * trace_callback is function-pointer shaped; `void*[]` collapsed
 * all to one untyped word type, so index 4 now names its real slot
 * instead of an array element. Size/section unchanged (5 words). */
typedef void (*LogTraceCallback)(const char *);
static struct {
    void *trace_destination;              /* +0x00 FILE* slot */
    int lines_written;                    /* +0x04 */
    void *trace_destination_backup_name;  /* +0x08 char* slot */
    void *trace_destination_name;         /* +0x0c char* slot */
    LogTraceCallback trace_callback;      /* +0x10 */
} s_log_state;

/* Binary packet_names: LOCAL OBJECT 64B @0x6a0fe8 (.data sec25,
 * symtab packet_names sz64), plus GLOBAL HIDDEN OBJECT 4B
 * MQTTClient_packet_names @0x6a1028 (sec25) = &packet_names[0]
 * (upstream MQTTPacket.c: `const char** MQTTClient_packet_names
 * = packet_names;` -- 4B pointer alias, not a second table;
 * .data word @0x6a1028 is 0x6a0fe8). Table is `const char*[]`
 * (not `*const`): elements are writable pointers in .data. */
static const char *packet_names[] = {
    "RESERVED", "CONNECT", "CONNACK", "PUBLISH", "PUBACK", "PUBREC", "PUBREL",
    "PUBCOMP", "SUBSCRIBE", "SUBACK", "UNSUBSCRIBE", "UNSUBACK", "PINGREQ",
    "PINGRESP", "DISCONNECT", "AUTH"
};
const char **MQTTClient_packet_names = packet_names;

// TU: lib_batch8_paho_mqtt.c — paho-mqtt-c 1.3.13 (LIBRARY, -O2 -fPIC)
// cluster (see TU-boundary note above): VA-ordered remainder bodies,
// interleaved with the remaining paho bodies in paho_mqtt_c.c /
// lib_batch7_paho_mqtt.c (original link order).

// ADDRESS: FIRMWAREEXE 0x0038b3dc
const char *MQTTPacket_name(int ptype)
{
    return ((unsigned int)ptype <= 15) ? packet_names[ptype] : "UNKNOWN";
}

// ADDRESS: FIRMWAREEXE 0x0038f73c
void Log_setTraceCallback(void *callback)
{
    s_log_state.trace_callback = (LogTraceCallback)callback;
}

/* Upstream paho-mqtt-c 1.3.13 Thread.h: cond_type_struct is
 * {pthread_cond_t cond; pthread_mutex_t mutex;} (cond 48B at +0,
 * mutex at +48 on eglibc ARM32), destroyed mutex-first. Binary
 * @0x391310 matches: first call arg condvar+48 (&mutex, `adds #48`
 * @0x391314), second condvar (&cond); rc kept from last call.
 * Previous spelling swapped names/offsets; restored upstream
 * order/names (identical call sequence/relocs, still RELOC). */
typedef struct { pthread_cond_t cond; pthread_mutex_t mutex; } cond_type_struct;

// ADDRESS: FIRMWAREEXE 0x00391310
int Thread_destroy_cond(cond_type_struct *condvar)
{
    int rc = 0;
    rc = pthread_mutex_destroy(&condvar->mutex);
    rc = pthread_cond_destroy(&condvar->cond);
    free(condvar);
    return rc;
}
