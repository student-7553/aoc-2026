#include <stdlib.h>
#include <string.h>

typedef struct
{
    char *subStr;  // owned
    char *mainStr; // owned
} Entry;

typedef struct
{
    Entry *data; // array of Entry structs, each owning its strings
    size_t size;
    size_t capacity;
} EntryVec;

void entryvec_init(EntryVec *v)
{
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

// Copies s into newly allocated memory. Returns NULL on failure.
static char *str_copy(const char *s)
{
    size_t len = strlen(s);
    char *copy = malloc(len + 1);
    if (copy == NULL)
        return NULL;
    memcpy(copy, s, len + 1); // includes the '\0'
    return copy;
}

// Frees the strings an Entry owns
static void entry_free(Entry *e)
{
    free(e->subStr);
    free(e->mainStr);
    e->subStr = NULL;
    e->mainStr = NULL;
}

// Copies both strings into a new entry in the vector. Returns 0 on success, -1 on failure.
int entryvec_push(EntryVec *v, const char *subStr, const char *mainStr)
{
    if (v->size == v->capacity)
    {
        size_t newCap = v->capacity ? v->capacity * 2 : 8;
        Entry *tmp = realloc(v->data, newCap * sizeof *tmp);
        if (tmp == NULL)
            return -1; // old data is still valid
        v->data = tmp;
        v->capacity = newCap;
    }

    // copy both first, so a failure leaves the vector unchanged
    char *subCopy = str_copy(subStr);
    if (subCopy == NULL)
        return -1;

    char *mainCopy = str_copy(mainStr);
    if (mainCopy == NULL)
    {
        free(subCopy); // don't leak the first copy
        return -1;
    }

    v->data[v->size].subStr = subCopy;
    v->data[v->size].mainStr = mainCopy;
    v->size++;
    return 0;
}

const Entry *entryvec_get(const EntryVec *v, size_t i)
{
    return &v->data[i]; // caller must ensure i < v->size
}

void entryvec_free(EntryVec *v)
{
    for (size_t i = 0; i < v->size; i++)
        entry_free(&v->data[i]); // free both strings of each entry
    free(v->data);
    entryvec_init(v);
}

// Appends copies of every entry in src to dest. Returns 0 on success, -1 on failure.
// src is left unchanged. On failure, dest keeps any entries added before the error.
int entryvec_merge(EntryVec *dest, const EntryVec *src)
{
    for (size_t i = 0; i < src->size; i++)
    {
        if (entryvec_push(dest, src->data[i].subStr, src->data[i].mainStr) != 0)
            return -1;
    }
    return 0;
}