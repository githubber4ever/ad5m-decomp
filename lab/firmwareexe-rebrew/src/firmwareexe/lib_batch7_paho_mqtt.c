// TU boundary (consolidation review): single library TU (Paho MQTT
// client helpers, 0x0037fe10-0x003975cc range, one C flag set). Already
// consolidated; do not merge with C++ batch TUs or mask.c.

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdio.h>

typedef struct ListElementStruct {
    struct ListElementStruct *prev;
    struct ListElementStruct *next;
    void *content;
} ListElement;

typedef struct {
    ListElement *first;
    ListElement *last;
    ListElement *current;
    int count;
    size_t size;
} List;

typedef struct NodeStruct {
    struct NodeStruct *parent;
    struct NodeStruct *child[2];
    void *content;
    size_t size;
    unsigned int red : 1;
} Node;

typedef struct {
    Node *root;
    int (*compare)(void *, void *, int);
} TreeIndex;

typedef struct {
    TreeIndex index[2];
    int indexes;
    int count;
    size_t size;
    unsigned int heap_tracking : 1;
    unsigned int allow_duplicate_keys : 1;
} Tree;

typedef struct {
    int count;
    int max_count;
    int length;
    void *array;
} MQTTProperties;

typedef struct {
    uint8_t pad0[0x94];
    void *c;
} MQTTClientSession;

extern void Log_setTraceLevel(int level);
extern void Log_setTraceCallback(void *callback);
extern int MQTTPacket_VBIlen(int rem_len);
extern struct timeval MQTTTime_start_clock(void);
extern void nextOrClose(void *c, int rc, char *message);

// ADDRESS: FIRMWAREEXE 0x00382018
void MQTTAsync_setTraceLevel(int level)
{
    Log_setTraceLevel(level);
}

// ADDRESS: FIRMWAREEXE 0x0038201c
void MQTTAsync_setTraceCallback(void *callback)
{
    Log_setTraceCallback(callback);
}

// ADDRESS: FIRMWAREEXE 0x003975cc
int TreeStringCompare(void *a, void *b, int value)
{
    (void)value;
    return strcmp((char *)a, (char *)b);
}

// ADDRESS: FIRMWAREEXE 0x0039311c
void ListZero(List *newl)
{
    memset(newl, '\0', sizeof(List));
}

// ADDRESS: FIRMWAREEXE 0x003910e4
int Thread_check_sem(sem_t *sem)
{
    return sem_trywait(sem) == 0;
}

// ADDRESS: FIRMWAREEXE 0x003969fc
void TreeAddIndex(Tree *aTree, int (*compare)(void *, void *, int))
{
    aTree->index[aTree->indexes].compare = compare;
    aTree->indexes++;
}

// ADDRESS: FIRMWAREEXE 0x00396eb0
Node *TreeMinimum(Node *curnode)
{
    if (curnode)
        while (curnode->child[0])
            curnode = curnode->child[0];
    return curnode;
}

// ADDRESS: FIRMWAREEXE 0x003975b8
int TreePtrCompare(void *a, void *b, int value)
{
    (void)value;
    return (a > b) ? -1 : (a == b) ? 0 : 1;
}

// ADDRESS: FIRMWAREEXE 0x003937a4
int MQTTProperties_len(MQTTProperties *props)
{
    int rc = 0;

    if (props == NULL)
        rc = 1;
    else
        rc = props->length + MQTTPacket_VBIlen(props->length);
    return rc;
}

// ADDRESS: FIRMWAREEXE 0x0037fe10
void MQTTAsync_init_rand(void)
{
    struct timeval now = MQTTTime_start_clock();
    srand((unsigned int)now.tv_usec);
}

// ADDRESS: FIRMWAREEXE 0x003975a0
int TreeIntCompare(void *a, void *b, int value)
{
    int i = *((int *)a);
    int j = *((int *)b);
    (void)value;
    return (i > j) ? -1 : (i == j) ? 0 : 1;
}

// ADDRESS: FIRMWAREEXE 0x00394654
size_t Base64_encodeLength(const unsigned char *in, size_t in_len)
{
    size_t out_len;
    (void)in;
    out_len = ((4 * in_len / 3) + 3) & ~3;
    return out_len;
}

// ADDRESS: FIRMWAREEXE 0x003869fc
void MQTTProtocol_closeSession(MQTTClientSession *client, int sendwill)
{
    (void)sendwill;
    nextOrClose(client->c, -3, "closeSession");
}

extern void StackTrace_entry(const char *name, int line, int level);
extern void StackTrace_exit(const char *name, int line, int level, int *arg);
extern void *mymalloc(const char *file, int line, size_t size);
extern void myfree(const char *file, int line, void *ptr);
extern void MQTTProperties_free(void *props);

struct MQTTAsyncVersionInfo {
    char *name;
    char *value;
};

static struct {
    uint32_t pad0;
    struct MQTTAsyncVersionInfo entries[3];
    struct MQTTAsyncVersionInfo terminator;
    uint8_t pad24[0x68 - 0x24];
    char errorBuf[30];
} s_asyncGlobals;

extern void Log(int level, int trace, const char *format, ...);

// ADDRESS: FIRMWAREEXE 0x00382020
struct MQTTAsyncVersionInfo *MQTTAsync_getVersionInfo(void)
{
    s_asyncGlobals.entries[0].name = "Product name";
    s_asyncGlobals.entries[0].value = "Eclipse Paho Asynchronous MQTT C Client Library";
    s_asyncGlobals.entries[1].name = "Version";
    s_asyncGlobals.entries[1].value = "1.3.13";
    s_asyncGlobals.entries[2].name = "Build level";
    s_asyncGlobals.entries[2].value = "2026-04-21T08:23:12Z";
    s_asyncGlobals.terminator.name = NULL;
    s_asyncGlobals.terminator.value = NULL;
    return &s_asyncGlobals.entries[0];
}

// Target (0x00382074, 302B): prologue at +4 is push {r3,r4,r5,lr},
// every TBB case ends pop {r3,r4,r5,pc}; GCC 4.9 -O2 shrink-wraps to
// push {r4,lr} in default branch only (STUB 42/302B). Plain -O2 gets
// NEAR_MATCHING 302/302B by sizing code but wrong regalloc (r4 only
// vs r3-r5) and movw/movt string loads. Per-function no-shrink-wrap
// attribute is ignored by GCC 4.9 (same NEAR_MATCHING output);
// TU-wide -fno-shrink-wrap breaks sleep etc. Left plain pending
// a regalloc-forcing TU split (out of scope for this batch).
// ADDRESS: FIRMWAREEXE 0x00382074
char *MQTTAsync_strerror(int code)
{
    switch (code) {
    case -19:
        return "maxBufferedMessages in the connect options must be >= 0";
    case -18:
        return "Connect or disconnect command ignored";
    case -17:
        return "Zero length will topic on connect";
    case -16:
        return "Client created for another version of MQTT";
    case -15:
        return "Options for wrong MQTT version";
    case -14:
        return "Invalid protocol scheme";
    case -13:
        return "SSL is not supported";
    case -12:
        return "No more messages can be buffered";
    case -11:
        return "Operation discarded before completion";
    case -10:
        return "Too many pending commands";
    case -9:
        return "Invalid QoS value";
    case -8:
        return "Bad structure";
    case -7:
        return "Topic containing NULL characters has been truncated";
    case -6:
        return "Invalid (NULL) parameter";
    case -5:
        return "Invalid UTF8 string";
    case -4:
        return "Maximum in-flight messages amount reached";
    case -3:
        return "Disconnected";
    case -2:
        return "Persistence error";
    case -1:
        return "Failure";
    case 0:
        return "Success";
    default: {
        int n = snprintf(s_asyncGlobals.errorBuf, 30, "Unknown error code %d", code);
        if ((unsigned int)n > 29) {
            Log(5, 0, "Error writing %d chars with snprintf", n);
            s_asyncGlobals.errorBuf[29] = '\0';
        }
        return s_asyncGlobals.errorBuf;
    }
    }
}

// Target (0x003821a4, 84B): entry-name pool in r6 (ldr [pc]), path
// pool in r5 via movw/movt, pop.w epilogue. GCC 4.9 -O2 emits mis-
// placed 5B stub body (SIZE_MISMATCH 5/84B); per-function Os swaps
// r5/r6 allocation (STUB regression) so left plain. Same for
// MQTTAsync_free below (0x003821f8: -O2 STUB 4/60B, Os 56B mismatch).
// ADDRESS: FIRMWAREEXE 0x003821a4
void MQTTAsync_freeMessage(void *msg)
{
    void **slot = (void **)msg;
    StackTrace_entry("MQTTAsync_freeMessage", 1821, 3);
    MQTTProperties_free((char *)*slot + 32);
    myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsync.c", 1823, *(void **)((char *)*slot + 12));
    myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsync.c", 1824, *slot);
    *slot = NULL;
    StackTrace_exit("MQTTAsync_freeMessage", 1826, 0, 3);
}

// ADDRESS: FIRMWAREEXE 0x003821f8
void MQTTAsync_free(void *ptr)
{
    StackTrace_entry("MQTTAsync_free", 1828, 3);
    myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsync.c", 1829, ptr);
    StackTrace_exit("MQTTAsync_free", 1830, 0, 3);
}

// ADDRESS: FIRMWAREEXE 0x00382234
void *MQTTAsync_malloc(size_t size)
{
    void *result;
    int rc = 0;
    StackTrace_entry("MQTTAsync_malloc", 1843, 3);
    result = mymalloc("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsync.c", 1844, size);
    rc = result != NULL;
    StackTrace_exit("MQTTAsync_malloc", 1846, &rc, 3);
    return result;
}

// ADDRESS: FIRMWAREEXE 0x00382900
void MQTTAsync_sleep(int seconds)
{
    StackTrace_entry("MQTTAsync_sleep", 105, 3);
    usleep((useconds_t)seconds * 1000);
    StackTrace_exit("MQTTAsync_sleep", 111, 0, 3);
}
