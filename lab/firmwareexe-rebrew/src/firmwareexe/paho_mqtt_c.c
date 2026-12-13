#include <stdint.h>
#include <stddef.h>
#include <sys/time.h>

typedef struct {
    unsigned char pad0[0x1c];
    int socket;
} MQTTNetwork;

typedef struct {
    unsigned char pad0[0x0c];
    MQTTNetwork *net;
} MQTTClientObj;

typedef struct {
    unsigned char pad0[0x14];
    int msgid;
} MQTTCommand;

typedef struct {
    unsigned char pad0[0x08];
    int msgid;
} MQTTMessageObj;

typedef struct {
    int len;
    char *data;
} MQTTLenString;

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

typedef struct {
    unsigned char pad0[0x08];
    void *ptr;
} HeapItem;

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
} Tree;

// ADDRESS: FIRMWAREEXE 0x00382284
int clientSockCompare(void *a, void *b)
{
    if (a == NULL || b == NULL)
        return 0;
    MQTTClientObj *c = (MQTTClientObj *)a;
    if (c->net == NULL)
        return 0;
    return c->net->socket == *(int *)b;
}

// ADDRESS: FIRMWAREEXE 0x00382294
int clientStructCompare(void *a, void *b)
{
    if (a == NULL)
        return (b == NULL);
    MQTTClientObj *c = (MQTTClientObj *)a;
    return c->net == (MQTTNetwork *)b;
}

// ADDRESS: FIRMWAREEXE 0x003822a0
int cmdMessageIDCompare(void *a, void *b)
{
    if (a == NULL || b == NULL)
        return 0;
    MQTTCommand *cmd = (MQTTCommand *)a;
    return cmd->msgid == *(int *)b;
}

// ADDRESS: FIRMWAREEXE 0x00386c7c
int64_t MQTTTime_difftime(struct timeval new_t, struct timeval old_t)
{
    struct timeval res;
    res.tv_sec = new_t.tv_sec - old_t.tv_sec;
    res.tv_usec = new_t.tv_usec - old_t.tv_usec;
    if (res.tv_usec < 0) {
        --res.tv_sec;
        res.tv_usec += 1000000;
    }
    return ((int64_t)res.tv_sec) * 1000 + res.tv_usec / 1000;
}

// ADDRESS: FIRMWAREEXE 0x00386d30
int messageIDCompare(void *a, void *b)
{
    if (a == NULL || b == NULL)
        return 0;
    MQTTMessageObj *m = (MQTTMessageObj *)a;
    return m->msgid == *(int *)b;
}

// ADDRESS: FIRMWAREEXE 0x0038bb9c
int readInt(char **pptr)
{
    if (pptr == NULL || *pptr == NULL)
        return 0;
    char *ptr = *pptr;
    int len = 256 * ((unsigned char)(*ptr)) + ((unsigned char)(*(ptr + 1)));
    *pptr += 2;
    return len;
}

// ADDRESS: FIRMWAREEXE 0x0038bc28
char readChar(char **pptr)
{
    if (pptr == NULL || *pptr == NULL)
        return '\0';
    char c = **pptr;
    (*pptr)++;
    return c;
}

// ADDRESS: FIRMWAREEXE 0x0038bc34
void writeChar(char **pptr, char c)
{
    if (pptr == NULL || *pptr == NULL)
        return;
    **pptr = c;
    (*pptr)++;
}

// ADDRESS: FIRMWAREEXE 0x0038bc40
void writeInt(char **pptr, int anInt)
{
    if (pptr == NULL || *pptr == NULL)
        return;
    **pptr = (char)(anInt / 256);
    (*pptr)++;
    **pptr = (char)(anInt % 256);
    (*pptr)++;
}

// ADDRESS: FIRMWAREEXE 0x0038c6a0
void writeInt4(char **pptr, unsigned int anInt)
{
    if (pptr == NULL || *pptr == NULL)
        return;
    **pptr = (char)(anInt / 16777216);
    (*pptr)++;
    anInt %= 16777216;
    **pptr = (char)(anInt / 65536);
    (*pptr)++;
    anInt %= 65536;
    **pptr = (char)(anInt / 256);
    (*pptr)++;
    **pptr = (char)(anInt % 256);
    (*pptr)++;
}

// ADDRESS: FIRMWAREEXE 0x0038c6d4
int readInt4(char **pptr)
{
    if (pptr == NULL || *pptr == NULL)
        return 0;
    unsigned char *ptr = (unsigned char *)*pptr;
    int value = 16777216 * (*ptr) + 65536 * (*(ptr + 1)) + 256 * (*(ptr + 2)) + (*(ptr + 3));
    *pptr += 4;
    return value;
}

// ADDRESS: FIRMWAREEXE 0x0038c734
int MQTTLenStringRead(MQTTLenString *data, char **pptr, char *enddata)
{
    int rc = -1;
    if (data == NULL || pptr == NULL || *pptr == NULL || enddata == NULL)
        return rc;
    if (enddata - (*pptr) > 1) {
        data->len = readInt(pptr);
        if (data->len >= 0 && (size_t)data->len <= (size_t)(enddata - (*pptr))) {
            data->data = *pptr;
            *pptr += data->len;
            rc = data->len + 2;
        }
    }
    return rc;
}

// ADDRESS: FIRMWAREEXE 0x0038c768
int MQTTPacket_VBIlen(int rem_len)
{
    int rc = 0;
    if (rem_len < 128)
        rc = 1;
    else if (rem_len < 16384)
        rc = 2;
    else if (rem_len < 2097152)
        rc = 3;
    else
        rc = 4;
    return rc;
}

// ADDRESS: FIRMWAREEXE 0x0038c788
int MQTTPacket_VBIdecode(int (*getcharfn)(char *, int), unsigned int *value)
{
    char c;
    int multiplier = 1;
    int len = 0;
    *value = 0;
    do {
        int rc = 0;
        if (++len > 4) {
            rc = -1;
            goto exit;
        }
        rc = (*getcharfn)(&c, 1);
        if (rc != 1)
            goto exit;
        *value += (c & 127) * multiplier;
        multiplier *= 128;
    } while ((c & 128) != 0);
exit:
    return len;
}

// ADDRESS: FIRMWAREEXE 0x0038d2e4
int cmpfds(const void *p1, const void *p2)
{
    if (p1 == NULL || p2 == NULL)
        return (p1 == p2) ? 0 : -1;
    int key1 = *(int *)p1;
    int key2 = *(int *)p2;
    return (key1 == key2) ? 0 : ((key1 < key2) ? -1 : 1);
}

// ADDRESS: FIRMWAREEXE 0x0038dc5c
void Socket_addPendingWrite(int socket)
{
    (void)socket;
}

// ADDRESS: FIRMWAREEXE 0x0038dc60
void Socket_clearPendingWrite(int socket)
{
    (void)socket;
}

// ADDRESS: FIRMWAREEXE 0x00392958
int socketcompare(void *a, void *b)
{
    if (a == NULL || b == NULL)
        return 0;
    return *(int *)a == *(int *)b;
}

// ADDRESS: FIRMWAREEXE 0x00392968
int pending_socketcompare(void *a, void *b)
{
    if (a == NULL || b == NULL)
        return 0;
    return *(int *)a == *(int *)b;
}

// ADDRESS: FIRMWAREEXE 0x00393148
void ListAppendNoMalloc(List *aList, void *content, ListElement *newel, size_t size)
{
    if (aList == NULL || newel == NULL)
        return;
    newel->content = content;
    newel->next = NULL;
    newel->prev = aList->last;
    if (aList->first == NULL)
        aList->first = newel;
    else
        aList->last->next = newel;
    aList->last = newel;
    ++(aList->count);
    aList->size += size;
}

// ADDRESS: FIRMWAREEXE 0x00393724
ListElement *ListNextElement(List *aList, ListElement **pos)
{
    if (aList == NULL || pos == NULL)
        return NULL;
    return *pos = (*pos == NULL) ? aList->first : (*pos)->next;
}

// ADDRESS: FIRMWAREEXE 0x00393734
ListElement *ListPrevElement(List *aList, ListElement **pos)
{
    if (aList == NULL || pos == NULL)
        return NULL;
    return *pos = (*pos == NULL) ? aList->last : (*pos)->prev;
}

// ADDRESS: FIRMWAREEXE 0x00393744
int intcompare(void *a, void *b)
{
    if (a == NULL || b == NULL)
        return 0;
    return *(int *)a == *(int *)b;
}

// ADDRESS: FIRMWAREEXE 0x00396260
int ptrCompare(void *a, void *b, int value)
{
    if (a == NULL || (value && b == NULL))
        return -1;
    a = ((HeapItem *)a)->ptr;
    if (value)
        b = ((HeapItem *)b)->ptr;
    return (a > b) ? -1 : (a == b) ? 0 : 1;
}

// ADDRESS: FIRMWAREEXE 0x00396a28
int isRed(Node *aNode)
{
    return (aNode != NULL) && (aNode->red);
}

// ADDRESS: FIRMWAREEXE 0x00396a34
int isBlack(Node *aNode)
{
    return (aNode == NULL) || (aNode->red == 0);
}

// ADDRESS: FIRMWAREEXE 0x00396e7c
Node *TreeFind(Tree *aTree, void *key)
{
    if (aTree == NULL)
        return NULL;
    int result = 0;
    Node *curnode = aTree->index[0].root;
    while (curnode) {
        result = aTree->index[0].compare(curnode->content, key, 0);
        if (result == 0)
            break;
        curnode = curnode->child[result > 0];
    }
    return curnode;
}

// ADDRESS: FIRMWAREEXE 0x00396f3c
Node *TreeNextElement(Tree *aTree, Node *curnode)
{
    if (aTree == NULL)
        return NULL;
    if (curnode == NULL) {
        curnode = aTree->index[0].root;
        if (curnode) {
            while (curnode->child[0])
                curnode = curnode->child[0];
        }
    } else if (curnode->child[1]) {
        curnode = curnode->child[1];
        while (curnode->child[0])
            curnode = curnode->child[0];
    } else {
        Node *parent = curnode->parent;
        while (parent && curnode == parent->child[1]) {
            curnode = parent;
            parent = parent->parent;
        }
        curnode = parent;
    }
    return curnode;
}
