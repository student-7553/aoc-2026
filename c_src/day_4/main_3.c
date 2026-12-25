#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <limits.h>
#include "../helper.c"
#include "../substring.c"
#include "../vectorStr.c"

char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

static void die(const char *msg)
{
    fprintf(stderr, "error: %s\n", msg);
    exit(1);
}

// Appends an Entry whose strings are already allocated; the vector takes ownership (no copying)
static void push_owned(EntryVec *v, char *sub, char *main)
{
    if (v->size == v->capacity)
    {
        size_t newCap = v->capacity ? v->capacity * 2 : 8;
        Entry *tmp = realloc(v->data, newCap * sizeof *tmp);
        if (tmp == NULL)
            die("out of memory");
        v->data = tmp;
        v->capacity = newCap;
    }
    v->data[v->size].subStr = sub;
    v->data[v->size].mainStr = main;
    v->size++;
}

// New heap string: the first len chars of s, then c
static char *make_with(const char *s, size_t len, char c)
{
    char *out = malloc(len + 2);
    if (out == NULL)
        die("out of memory");
    memcpy(out, s, len);
    out[len] = c;
    out[len + 1] = '\0';
    return out;
}

// Extends every entry in list by each character in chars[0..nchars), pushing the
// survivors into next. i = characters consumed so far (the length of every mainStr).
// list is CONSUMED: surviving strings are moved into next, the rest are freed.
static void step(EntryVec *list, size_t i, const char *chars, size_t nchars, EntryVec *next)
{
    if (list->size == 0)
    {
        for (size_t k = 0; k < nchars; k++)
            push_owned(next, make_with("", 0, chars[k]), make_with("", 0, chars[k]));
        return;
    }

    for (size_t c = 0; c < list->size; c++)
    {
        char *sub = list->data[c].subStr;
        char *main = list->data[c].mainStr;
        size_t L = strlen(sub);

        // Grow the pattern: only valid while sub is the whole prefix (sub == main).
        // The new sub and new main are the same text, so no check is needed.
        if (L == i)
        {
            for (size_t k = 0; k < nchars; k++)
                push_owned(next, make_with(main, i, chars[k]), make_with(main, i, chars[k]));
        }

        // Keep the pattern: the new char must equal sub[i % L] (O(1) instead of rescanning).
        // At most one char in chars can match, so the old strings are moved, not copied.
        char need = sub[i % L];
        int kept = 0;
        for (size_t k = 0; k < nchars; k++)
        {
            if (chars[k] == need)
            {
                char *grown = realloc(main, i + 2); // extend mainStr in place
                if (grown == NULL)
                    die("out of memory");
                grown[i] = need;
                grown[i + 1] = '\0';
                push_owned(next, sub, grown);
                kept = 1;
                break;
            }
        }
        if (!kept)
        {
            free(sub);
            free(main);
        }
    }

    free(list->data); // only the array: the strings were moved or freed above
    entryvec_init(list);
}

char *singleLineResult(char *counter, int *result)
{
    EntryVec list;
    entryvec_init(&list);

    char *currentCounter = counter;
    size_t i = 0; // characters consumed so far

    while (*currentCounter != '\0')
    {
        if (*currentCounter == '\n' || *currentCounter == '\r')
        {
            currentCounter++;
            continue;
        }

        EntryVec next;
        entryvec_init(&next);

        if (*currentCounter == '?')
            step(&list, i, colors, 6, &next);
        else
            step(&list, i, currentCounter, 1, &next);

        list = next; // step() already emptied the old list
        currentCounter++;
        i++;
    }

    int lineResult = INT_MAX;
    for (size_t c = 0; c < list.size; c++)
    {
        int len = (int)strlen(list.data[c].subStr);
        if (lineResult > len)
        {
            lineResult = len;
        }
    }
    if (list.size == 0)
        lineResult = 0; // empty input: don't add INT_MAX (would overflow)

    *result = *result + lineResult;

    entryvec_free(&list);

    if (*currentCounter == '\r')
        currentCounter++;
    if (*currentCounter == '\0')
    {
        return currentCounter;
    }
    return currentCounter + 1;
}

int main(void)
{
    size_t size = 0;
    char *fileBuffer = read_file("input.txt", &size);
    // char *fileBuffer = read_file("test.txt", &size);
    if (fileBuffer == NULL)
        die("could not read input file");

    char *counter = fileBuffer;
    int totalResult = 0;

    while (*counter != '\0')
    {
        counter = singleLineResult(counter, &totalResult);
    }

    printf("answer:%d\n", totalResult);

    free(fileBuffer); // remove this if read_file doesn't return malloc'd memory
    return 0;
}