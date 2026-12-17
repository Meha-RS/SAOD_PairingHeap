#include "pairing_heap.h"

// Безопасное выделение
static void *xmalloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL && size > 0) {
        fprintf(stderr, "Ошибка: не удалось выделить память (%zu байт)\n", size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

static void *xrealloc(void *ptr, size_t size) {
    void *new_ptr = realloc(ptr, size);
    if (new_ptr == NULL && size > 0) {
        fprintf(stderr, "Ошибка: не удалось перевыделить память (%zu байт)\n", size);
        exit(EXIT_FAILURE);
    }
    return new_ptr;
}

// Создание
PairHeap *PairHeap_create(void){
    PairHeap *h = xmalloc(sizeof *h);
    h->root = NULL;
    h->size = 0;
    return h;
}

PairNode *PairNode_create(int key, char value){
    PairNode *n = xmalloc(sizeof *n);
    n->value = value;
    n->key = key;
    n->parent = NULL;
    n->child = NULL;
    n->sibling = NULL;
    n->prev = NULL;
    return n;
}

// Очистка/Удаление
void PairHeap_clear(PairHeap *h){
    if(!h) return;

    size_t cap = 64, top = 0;
    PairNode **stack = xmalloc(cap * sizeof *stack);
    if (h->root) stack[top++] = h->root;

    while (top) {
        PairNode *n = stack[--top];
        for (PairNode *c = n->child; c; c = c->sibling) {
            if (top == cap) {
                cap *= 2;
                stack = xrealloc(stack, cap * sizeof *stack);
            }
            stack[top++] = c;
        }
        free(n);
    }

    free(stack);
    h->root = NULL;
    h->size = 0;
}

void PairHeap_destroy(PairHeap *h){
    if(!h) return;
    PairHeap_clear(h);
    free(h);
}

// Объединение
static PairNode *merge_roots(PairNode *a, PairNode *b)
{
    if (!a) return b;
    if (!b) return a;

    if (b->key < a->key) {
        PairNode *tmp = a;
        a = b;
        b = tmp;
    }

    b->sibling = a->child;
    if (a->child)
        a->child->prev = b;
    
    b->prev = NULL;
    b->parent = a;
    a->child = b;

    return a;
}

void PairHeap_merge(PairHeap *dst, PairHeap *src){
    if (!dst || !src || dst == src) return;
    dst->root = merge_roots(dst->root, src->root);
    if(dst->root)
        dst->root->parent = NULL;
    dst->size += src->size;
    src->root = NULL;
    src->size = 0;
}

// Добавление
PairNode *PairHeap_insert(PairHeap *h, int key, char value){
    if(!h) return NULL;
    PairNode *n = PairNode_create(key, value);

    h->root = merge_roots(h->root, n);
    h->size++;
    return n;
}

// Работа с минимумом
PairNode *PairHeap_findMin(const PairHeap *h){
    if(!h || !h->root) return NULL;
    return h->root;
}

static PairNode *pairMergeSiblings(PairNode *c){
    PairNode *stack = NULL;

    while (c) {
        PairNode *a = c;
        PairNode *b = a->sibling;
        PairNode *rest = b ? b->sibling : NULL;

        a->sibling = NULL;
        a->prev = NULL;
        if (b) {
            b->sibling = NULL;
            b->prev = NULL;
        }

        PairNode *m = b ? merge_roots(a, b) : a;
        m->parent  = NULL;
        m->sibling = stack;
        if (stack)
            stack->prev = m; 
        stack = m;

        c = rest;
    }

    PairNode *result = NULL;
    while (stack) {
        PairNode *next = stack->sibling;
        stack->sibling = NULL;
        stack->prev = NULL; 
        result = merge_roots(result, stack);
        if (result)
            result->parent = NULL;
        stack = next;
    }
    return result;
}

PairNode *PairHeap_extractMin(PairHeap *h){
    if (!h || !h->root) return NULL;

    PairNode *min = h->root;
    h->root = pairMergeSiblings(min->child);
    if (h->root)
        h->root->parent = NULL; 
    min->parent = min->sibling = min->child = min->prev = NULL;
    h->size--;
    return min;
}

// Понижение ключа
static void detachFromParent(PairNode *node){
    PairNode *p = node->parent;
    if (!p) return;

    if (p->child == node)
        p->child = node->sibling;
    else if (node->prev)
        node->prev->sibling = node->sibling;

    if (node->sibling)
        node->sibling->prev = node->prev;

    node->parent = NULL;
    node->sibling = NULL;
    node->prev = NULL;
}

void PairHeap_decreaseKey(PairHeap *h, PairNode *node, int newKey) {
    if (!h || !node || newKey >= node->key) return;
    node->key = newKey;
    if (node == h->root) return;
    if (node->parent && node->key >= node->parent->key) return;
    detachFromParent(node);
    h->root = merge_roots(h->root, node);
    h->root->parent = NULL;
}

// Удаление произвольного узла по хэндлу
void PairHeap_delete(PairHeap *h, PairNode *node){
    if(!h || !node) return;

    PairNode *children = node->child;
    node->child = NULL;

    if (node == h->root) {
        h->root = pairMergeSiblings(children);
    } else {
        detachFromParent(node);
        h->root = merge_roots(h->root, pairMergeSiblings(children));
    }
    if (h->root)
        h->root->parent = NULL;

    free(node);
    h->size--;
}

// Вывод кучи
static void printNode(const PairNode *n, int depth){
    for (int i = 0; i < depth; i++)
        printf("  ");
    printf("%d (%c)\n", n->key, n->value);

    for (const PairNode *c = n->child; c; c = c->sibling)
        printNode(c, depth + 1);
}

void PairHeap_print(const PairHeap *h)
{
    if (!h || !h->root){
        printf("(empty)\n");
        return;
    }
    printf("size = %zu\n", h->size);
    printNode(h->root, 0);
}