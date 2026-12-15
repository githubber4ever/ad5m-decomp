#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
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
 * ffsdk or C++ batch bodies here.
 * Consolidation review 2026-12-14: splitting into per-upstream
 * MQTTPacket.c / Log.c / Thread.c files would need a
 * `rebrew source rehome` per VA plus deletion of this file;
 * the plain--O2 library TU paho_mqtt_c.c already documents
 * (header, 2026-12-14) that folding this -O2 -fPIC fragment
 * into it needs that rehome and flag separation from its
 * 26 plain--O2 rows. No VA-contiguous same-flag destination
 * exists in scope, so the three bodies stay here VA-ordered;
 * re-verified RELOC 3/3 after this note.
 * 2026-12-14 note (`match-lib --dry-run`, not re-runnable
 * lane-27: third_party/paho.mqtt.c is an uninitialized empty
 * submodule dir in this worktree): default -O2 probe matches
 * 74 (41 EXACT, 33 RELOC, 3580B): 35 already LIBRARY-tomled,
 * 27 file-less LIBRARY verdicts, 3 file-less no-kind RELOC
 * verdicts, 9 absent from toml (MQTTAsyncUtils sourceless
 * candidates for toml owner via match-lib --apply).
 * --flag-grid winner is -O3 -fPIC (156: 38 EXACT, 118 RELOC,
 * 22264B) -- upstream flags, not this TU's bound -O2 -fPIC. */

/* Binary Log locals (.bss sec26, from 0x6a76d4; upstream Log.c
 * declaration order differs -- this projection keeps binary slot
 * order/types only up to trace_callback): trace_destination,
 * lines_written, trace_destination_backup_name,
 * trace_destination_name, trace_callback (+16, written by
 * Log_setTraceCallback @0x38f73c). Types per upstream Log.c/Log.h:
 * trace_destination is FILE*, *_name slots are char*, lines_written
 * is int, trace_callback is Log_traceCallback*. Upstream
 * paho-mqtt-c Log.h spells the level param `enum LOG_LEVELS`,
 * but the submodule source is not initialized in this worktree
 * and the binary evidences only slot order/types, so the param
 * stays `int` here (same ABI/codegen, RELOC-verified); no
 * LOG_LEVELS enumerator is claimed without that header.
 * Size/section unchanged (5 words). */
typedef void Log_traceCallback(int level, const char *message);
static struct {
    FILE *trace_destination;              /* +0x00 */
    int lines_written;                    /* +0x04 */
    char *trace_destination_backup_name;  /* +0x08 */
    char *trace_destination_name;         /* +0x0c */
    Log_traceCallback *trace_callback;    /* +0x10 */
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
/* Binary binding is GLOBAL HIDDEN (symtab: MQTTClient_packet_names
 * @0x6a1028, 4B OBJECT GLOBAL HIDDEN sec25 [ .data]); match it so
 * the alias has the stock visibility, not DEFAULT. */
__attribute__((visibility("hidden"))) const char **MQTTClient_packet_names =
    packet_names;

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
void Log_setTraceCallback(Log_traceCallback *callback)
{
    s_log_state.trace_callback = callback;
}

/* Upstream paho-mqtt-c 1.3.13 Thread.h: cond_type_struct is
 * {pthread_cond_t cond; pthread_mutex_t mutex;} (cond 48B at +0,
 * mutex at +48 on eglibc ARM32), destroyed mutex-first. Binary
 * @0x391310 matches: first call arg condvar+48 (&mutex, `adds #48`
 * @0x391314), second condvar (&cond); rc kept from last call.
 * Previous spelling swapped names/offsets; restored upstream
 * order/names (identical call sequence/relocs, still RELOC). */
typedef struct { pthread_cond_t cond; pthread_mutex_t mutex; } cond_type_struct;
typedef cond_type_struct *cond_type; /* upstream Thread.h typedef */

// ADDRESS: FIRMWAREEXE 0x00391310
int Thread_destroy_cond(cond_type condvar)
{
    int rc = 0;
    rc = pthread_mutex_destroy(&condvar->mutex);
    rc = pthread_cond_destroy(&condvar->cond);
    free(condvar);
    return rc;
}
