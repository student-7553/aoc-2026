#include <stdlib.h>

typedef struct
{
    char *data;
    size_t size;
    size_t capacity;
} CharVec;

void charvec_init(CharVec *v)
{
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int charvec_push(CharVec *v, char value)
{
    if (v->size == v->capacity)
    {
        size_t newCap = v->capacity ? v->capacity * 2 : 16;
        char *tmp = realloc(v->data, newCap * sizeof *tmp);
        if (tmp == NULL)
            return -1; // old data is still valid
        v->data = tmp;
        v->capacity = newCap;
    }
    v->data[v->size++] = value;
    return 0;
}

char charvec_get(const CharVec *v, size_t i)
{
    return v->data[i]; // caller must ensure i < v->size
}

void charvec_free(CharVec *v)
{
    free(v->data);
    charvec_init(v);
}

typedef struct
{
    CharVec *data;
    size_t size;
    size_t capacity;

} CharVecVec;

void charvecvec_init(CharVecVec *v)
{
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int charvecvec_push(CharVecVec *v, CharVec value)
{
    if (v->size == v->capacity)
    {
        size_t newCap = v->capacity ? v->capacity * 2 : 16;
        CharVec *tmp = realloc(v->data, newCap * sizeof *tmp);
        if (tmp == NULL)
            return -1; // old data is still valid

        v->data = tmp;
        v->capacity = newCap;
    }
    v->data[v->size++] = value;
    return 0;
}

CharVec *charvecvec_get(CharVecVec *v, size_t i)
{
    return &v->data[i]; // caller must ensure i < v->size
}

void charvecvec_free(CharVecVec *v)
{
    for (size_t i = 0; i < v->size; i++)
        charvec_free(&v->data[i]); // free each inner CharVec first
    free(v->data);
    charvecvec_init(v);
}