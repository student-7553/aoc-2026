#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;

} IntVec;

void vec_init(IntVec *v) {
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int vec_push(IntVec *v, int value) {
    if (v->size == v->capacity) {
        size_t newCap = v->capacity ? v->capacity * 2 : 8;
        int *tmp = realloc(v->data, newCap * sizeof *tmp);
        if (tmp == NULL)
            return -1; // old data is still valid
        v->data = tmp;
        v->capacity = newCap;
    }
    v->data[v->size++] = value;
    return 0;
}

void vec_free(IntVec *v) {
    free(v->data);
    vec_init(v);
}