#ifndef MINHEAP_H
#define MINHEAP_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdint.h> // Для SIZE_MAX
#include <stddef.h>

typedef struct minheap_node {
    int key;
    char *value;
} minheap_node;

typedef struct minheap {
    minheap_node *data;
    size_t size;
    size_t capacity;
} minheap;

minheap *minheap_create(size_t capacity);
void minheap_free(minheap *heap);

minheap *minheap_insert(minheap *heap, int key, char *value);
minheap *minheap_min(minheap *heap);
minheap *minheap_extractmin(minheap *heap, int *out);
minheap *minheap_decrease_key(minheap *heap, int key, int newkey);
minheap *minheap_decrease_key_at(minheap *heap, size_t idx, int newkey);
minheap *minheap_delete(minheap *heap, int key);
minheap *minheap_merge(minheap *a, minheap *b);

void minheap_print(const minheap *heap);

#endif