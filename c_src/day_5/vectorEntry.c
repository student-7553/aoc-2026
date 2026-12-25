
#include <stdio.h>
#include <stdlib.h>
// #include "../helper.c"
// #include "../substring.c"
// #include "../vectorStr.c"
#include <stddef.h>
#include <limits.h>

typedef enum EntryType
{
    APPEND,  // [A]
    REPLACE, // [A->B]
    MULT,    // [*A]
    DIVIDE,  // [/A]
    OCT,     // [oct]
    BKSP     // [bksp]
} EntryType;

typedef struct Entry
{
    EntryType type;
    int firstNumber;
    int secondNumber;
} Entry;

typedef struct Vector
{
    Entry *data;
    size_t size;
    size_t capacity;
} Vector;

void vec_init(Vector *v)
{
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int vec_push(Vector *v, Entry e)
{
    if (v->size == v->capacity)
    {
        size_t newCap = v->capacity ? v->capacity * 2 : 4;
        Entry *tmp = realloc(v->data, newCap * sizeof(Entry));
        if (!tmp)
            return -1; // allocation failed, old data still valid
        v->data = tmp;
        v->capacity = newCap;
    }
    v->data[v->size++] = e;
    return 0;
}

Entry *vec_get(Vector *v, size_t i)
{
    return (i < v->size) ? &v->data[i] : NULL;
}

int vec_pop(Vector *v, Entry *out)
{
    if (v->size == 0)
        return -1;
    *out = v->data[--v->size];
    return 0;
}

void vec_free(Vector *v)
{
    free(v->data);
    v->data = NULL;
    v->size = v->capacity = 0;
}

int str_to_int(const char *s, int *out)
{
    if (!s || !out)
        return -1;

    // skip leading whitespace
    while (*s == ' ' || *s == '\t' || *s == '\n')
        s++;

    int sign = 1;
    if (*s == '-')
    {
        sign = -1;
        s++;
    }
    else if (*s == '+')
    {
        s++;
    }

    if (*s < '0' || *s > '9')
        return -1; // no digits

    long long result = 0;
    while (*s >= '0' && *s <= '9')
    {
        result = result * 10 + (*s - '0');
        if (result * sign > INT_MAX || result * sign < INT_MIN)
            return -1; // overflow
        s++;
    }

    if (*s != '\0')
        return -1; // trailing garbage

    *out = (int)(result * sign);
    return 0;
}
