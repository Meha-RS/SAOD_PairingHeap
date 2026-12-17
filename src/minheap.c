#include "minheap.h"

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
minheap *minheap_create(size_t capacity){
    if (capacity == 0)
        capacity = 8;
    
    minheap *heap = (minheap *)xmalloc(sizeof(minheap));
    heap->data = (minheap_node *)xmalloc(sizeof(minheap_node) * capacity);
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}


// Удаление
void minheap_free(minheap *heap){
    if(!heap)
        return;
    
    for(size_t i = 0; i < heap->size; ++i)
        free(heap->data[i].value);
    free(heap->data);
    free(heap);
}


// Вставка элемента
static void sift_up(minheap *heap, size_t idx){
    while (idx > 0){
        size_t parent = (idx - 1) / 2;
        if(heap->data[parent].key <= heap->data[idx].key)
            break;
        minheap_node tmp = heap->data[parent];
        heap->data[parent] = heap->data[idx];
        heap->data[idx] = tmp;

        idx = parent;
    }
}

minheap *minheap_insert(minheap *heap, int key, char *value){
    if(!heap)
        return NULL;
    
    if(heap->size == heap->capacity){
        heap->capacity *= 2;
        heap->data = (minheap_node *)xrealloc(heap->data, sizeof(minheap_node) * heap->capacity);
    }


    char *new_value = NULL;
    if(value != NULL && strlen(value) > 0){
        size_t len = strlen(value) + 1;
        new_value = (char *)xmalloc(len);
        strcpy(new_value, value);
    }

    size_t idx = heap->size;
    heap->data[idx].key = key;
    heap->data[idx].value = new_value;
    heap->size++;

    sift_up(heap, idx);
    
    return heap;
}


// Работа с минимумом
minheap *minheap_min(minheap *heap){
    if(!heap || heap->size == 0)
        return NULL;
    return heap;
}

static void sift_down(minheap *heap, size_t idx){
    while(2 * idx + 1 < heap->size){
        size_t left = 2 * idx + 1;
        size_t right = 2 * idx + 2;
        size_t smallest = idx;

        if (left < heap->size && heap->data[left].key < heap->data[smallest].key)
            smallest = left;
        
        if (right < heap->size && heap->data[right].key < heap->data[smallest].key) 
            smallest = right;
        
        if (smallest == idx)
            break;

        minheap_node tmp = heap->data[idx];
        heap->data[idx] = heap->data[smallest];
        heap->data[smallest] = tmp;

        idx = smallest;
    }
}

// Слияние 
minheap *minheap_merge(minheap *a, minheap *b){
    if(!a || !b || a == b)
        return NULL;

    size_t total = a->size + b->size;
    minheap *c = minheap_create(total);

    size_t k = 0;
    for(size_t i = 0; i < a->size; ++i)
        c->data[k++] = a->data[i];
    for(size_t i = 0; i < b->size; ++i)
        c->data[k++] = b->data[i];

    c->size = k;
    a->size = 0;
    b->size = 0;

    for(size_t i = c->size / 2; i > 0; --i)
        sift_down(c, i - 1);

    return c;
}

minheap *minheap_extractmin(minheap *heap, int *out){
    if(!heap || heap->size == 0)
        return NULL;

    if (out) *out = heap->data[0].key;
    free(heap->data[0].value);

    if(heap->size == 1){
        heap->data[0].value = NULL;
        heap->size = 0;
        return heap;
    }

    heap->data[0] = heap->data[heap->size - 1];
    heap->size--;

    sift_down(heap, 0);
    return heap;
}


// Уменьшение ключа
static size_t found_key(minheap *heap, int key_found){
    for(size_t i = 0; i < heap->size; ++i)
        if(heap->data[i].key == key_found){
            return i;
        }
    return SIZE_MAX;
}

minheap *minheap_decrease_key_at(minheap *heap, size_t idx, int newkey){
    if(!heap || idx >= heap->size)
        return NULL;
    if(newkey >= heap->data[idx].key)
        return heap;

    heap->data[idx].key = newkey;
    sift_up(heap, idx);
    return heap;
}

minheap *minheap_decrease_key(minheap *heap, int key, int newkey){
    if(!heap)
        return NULL;
    
    size_t idx = found_key(heap, key);
    if(idx == SIZE_MAX)
        return NULL;
    if(key <= newkey)
        return heap;    

    heap->data[idx].key = newkey;
    sift_up(heap, idx);
    return heap;
}


// Удаление
minheap *minheap_delete(minheap *heap, int key) {
    if (!heap)
        return NULL;

    size_t idx = found_key(heap, key);
    if (idx == SIZE_MAX)
        return NULL;

    heap->data[idx].key = INT_MIN;
    sift_up(heap, idx);

    return minheap_extractmin(heap, NULL);
}


// Вывод куччи
void minheap_print(const minheap *heap) {
    if (heap == NULL) {
        printf("minheap: (NULL)\n");
        return;
    }

    if (heap->size == 0) {
        printf("minheap: (пусто)\n");
        return;
    }

    printf("minheap (size=%zu, capacity=%zu):\n", heap->size, heap->capacity);
    for (size_t i = 0; i < heap->size; i++) {
        printf("  [%zu] key = %d, value = \"%s\"\n",
               i,
               heap->data[i].key,
               heap->data[i].value ? heap->data[i].value : "(null)");
    }
}