#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>
#include <semaphore.h>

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
    if (aTree == NULL || aTree->indexes < 0 ||
        aTree->indexes >= (int)(sizeof(aTree->index) / sizeof(aTree->index[0])))
        return;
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
