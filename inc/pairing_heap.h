#ifndef PAIRING_HEAP_H
#define PAIRING_HEAP_H

#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct PairNode{
    char value;
    int key;
    struct PairNode *parent;
    struct PairNode *sibling;
    struct PairNode *child;
    struct PairNode *prev;
} PairNode;

typedef struct PairHeap{
    PairNode *root;
    size_t size;
} PairHeap;

PairHeap *PairHeap_create(void);
PairNode *PairNode_create(int key, char value);

void PairHeap_clear(PairHeap *h);
void PairHeap_destroy(PairHeap *h);
void PairHeap_delete(PairHeap *h, PairNode *node);

void PairHeap_merge(PairHeap *dst, PairHeap *src);

PairNode *PairHeap_insert(PairHeap *h, int key, char value);
PairNode *PairHeap_findMin(const PairHeap *h);
PairNode *PairHeap_extractMin(PairHeap *h);
void PairHeap_decreaseKey(PairHeap *h, PairNode *node, int newKey);


void PairHeap_print(const PairHeap *h);


#endif