/*******************************************************************************
 * Copyright (c) 2009, 2020 IBM Corp.
 *
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Eclipse Public License v2.0
 * and Eclipse Distribution License v1.0 which accompany this distribution.
 *
 * The Eclipse Public License is available at
 *    https://www.eclipse.org/legal/epl-2.0/
 * and the Eclipse Distribution License is available at
 *   http://www.eclipse.org/org/documents/edl-v10.php.
 *
 * Contributors:
 *    Ian Craggs - initial implementation and documentation
 *******************************************************************************/

/* Tree removal from Eclipse Paho MQTT C, src/Tree.c. */
#include <stddef.h>

typedef struct Node {
    struct Node *parent;
    struct Node *child[2];
    void *content;
    size_t size;
    unsigned int red : 1;
} Node;

typedef struct {
    struct {
        Node *root;
        int (*compare)(void *, void *, int);
    } index[2];
    int indexes;
    int count;
    size_t size;
    unsigned int heap_tracking : 1;
    unsigned int allow_duplicates : 1;
} Tree;

extern void *TreeRemoveNodeIndex(Tree *, Node *, int);

static inline Node* TreeFindIndex1(Tree* aTree, void* key, int index, int value)
{
    int result = 0;
    Node* curnode = aTree->index[index].root;

    while (curnode)
    {
        result = aTree->index[index].compare(curnode->content, key, value);
        if (result == 0)
            break;
        else
            curnode = curnode->child[result > 0];
    }
    return curnode;
}

static inline Node* TreeFindIndex(Tree* aTree, void* key, int index)
{
    return TreeFindIndex1(aTree, key, index, 0);
}

static inline Node* TreeFindContentIndex(Tree* aTree, void* key, int index)
{
    return TreeFindIndex1(aTree, key, index, 1);
}

static inline void* TreeRemoveIndex(Tree* aTree, void* content, int index)
{
    Node* curnode = TreeFindContentIndex(aTree, content, index);

    if (curnode == NULL)
        return NULL;

    return TreeRemoveNodeIndex(aTree, curnode, index);
}

static __attribute__((noinline, noclone)) void* TreeRemoveKeyIndex(Tree* aTree, void* key, int index)
{
    Node* curnode = TreeFindIndex(aTree, key, index);
    void* content = NULL;
    int i;

    if (curnode == NULL)
        return NULL;

    content = TreeRemoveNodeIndex(aTree, curnode, index);
    for (i = 0; i < aTree->indexes; ++i)
    {
        if (i != index)
            content = TreeRemoveIndex(aTree, content, i);
    }
    return content;
}

// ADDRESS: FIRMWAREEXE 0x0039759c
// SYMBOL: TreeRemoveKey
void* TreeRemoveKey(Tree* aTree, void* key)
{
    return TreeRemoveKeyIndex(aTree, key, 0);
}
