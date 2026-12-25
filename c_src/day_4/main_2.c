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

int isCorrect(char *targetString, char *subString)
{
    char *currentTargetString = targetString;
    char *currentSubString = subString;
    while (*currentTargetString != '\0')
    {
        if (*currentTargetString != *currentSubString)
        {
            return 0;
        }
        currentTargetString++;
        currentSubString++;

        if (*currentSubString == '\0')
        {
            currentSubString = subString;
        }
    }

    return 1;
}

char *append_char(const char *s, char c)
{
    size_t len = strlen(s);
    char *out = malloc(len + 2);
    if (out == NULL)
        return NULL;
    memcpy(out, s, len);
    out[len] = c;
    out[len + 1] = '\0';
    return out;
}

EntryVec singleCheck(EntryVec *list, char nextChar)
{
    EntryVec newList;
    entryvec_init(&newList);

    if (list->size == 0)
    {
        char s[2] = {nextChar, '\0'};
        if (entryvec_push(&newList, s, s) != 0)
            die("out of memory");
        return newList;
    }

    for (size_t c = 0; c < list->size; c++)
    {
        char *newMainStr = append_char(list->data[c].mainStr, nextChar);
        // char *newSubStr = append_char(list->data[c].subStr, nextChar);

        // if (newMainStr == NULL || newSubStr == NULL)
        //     die("out of memory");

        if (isCorrect(newMainStr, list->data[c].subStr))
        {
            if (entryvec_push(&newList, list->data[c].subStr, newMainStr) != 0)
                die("out of memory");
        }

        if (strlen(list->data[c].mainStr) == strlen(list->data[c].subStr))
        {
            char *newSubStr = append_char(list->data[c].subStr, nextChar);
            // if (isCorrect(newMainStr, newSubStr))
            // {
            //     if (entryvec_push(&newList, newSubStr, newMainStr) != 0)
            //         die("out of memory");
            // }
            entryvec_push(&newList, newSubStr, newMainStr);
            free(newSubStr);
        }

        free(newMainStr);
    }

    return newList;
}

char *singleLineResult(char *counter, int *result)
{
    EntryVec list;
    entryvec_init(&list);

    char *currentCounter = counter;

    // a line ends at '\n', '\r' or the end of the buffer
    // while (*currentCounter != '\n' && *currentCounter != '\r' && *currentCounter != '\0')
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
        {
            for (int c = 0; c < 6; c++)
            {
                EntryVec part = singleCheck(&list, colors[c]);
                if (entryvec_merge(&next, &part) != 0)
                    die("out of memory");
                entryvec_free(&part);
            }
        }
        else
        {
            next = singleCheck(&list, *currentCounter);
        }

        entryvec_free(&list);
        list = next; // list now owns next's contents
        currentCounter++;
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
        lineResult = 0; // empty line: don't add INT_MAX (would overflow)

    *result = *result + lineResult;

    entryvec_free(&list);

    if (*currentCounter == '\r')
        currentCounter++;
    if (*currentCounter == '\0')
    {
        return currentCounter;
    }
    return currentCounter + 1; // skip the '\n'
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