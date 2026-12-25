#include <stdio.h>
#include <stdlib.h>
#include "../helper.c"
#include "../substring.c"
#include "../vectorStr.c"
#include <stddef.h>
#include <limits.h>

char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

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

char *char_to_str(char c)
{
    char *s = malloc(2);
    if (s == NULL)
        return NULL;
    s[0] = c;
    s[1] = '\0';
    return s;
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

EntryVec *singleCheck(EntryVec *list, char nextChar)
{
    EntryVec *newList = malloc(sizeof *newList);
    entryvec_init(newList);
    if (list->size == 0)
    {
        char s[2] = {nextChar, '\0'};
        entryvec_push(newList, s, s);
        return newList;
    }

    for (int c = 0; c < list->size; c++)
    {
        char *newMainStr = append_char(list->data[c].mainStr, nextChar);
        char *newSubStr = append_char(list->data[c].subStr, nextChar);
        int isValid1 = isCorrect(newMainStr, list->data[c].subStr);
        if (isValid1)
        {
            // printf("1:%s, %s\n", newMainStr, list->data[c].subStr);

            entryvec_push(newList, list->data[c].subStr, newMainStr);
        }

        int isValid2 = isCorrect(newMainStr, newSubStr);
        if (isValid2)
        {

            // printf("2:%s, %s\n", newSubStr, newMainStr);

            entryvec_push(newList, newSubStr, newMainStr);
        }

        free(newMainStr);
        free(newSubStr);
    }

    return newList;
}

char *singleLineResult(char *counter, int *result)
{

    EntryVec list;
    entryvec_init(&list);

    char *currentCounter = counter;
    int currentCharCounter = 0;

    // while (*currentCounter != '\n' && *currentCounter != '\0')
    while (*currentCounter != '\0')
    {
        if (*currentCounter != '\n')
        {
            currentCharCounter++;
            currentCounter++;
            continue;
        }
        if (*currentCounter == '?')
        {
            EntryVec *newList = malloc(sizeof *newList);
            entryvec_init(newList);

            for (int c = 0; c < 6; c++)
            {
                EntryVec *newCurrentList = singleCheck(&list, colors[c]);
                entryvec_merge(newList, newCurrentList);
                entryvec_free(newCurrentList);
            }

            entryvec_free(&list);
            list = *newList;
            currentCharCounter++;
            currentCounter++;
            continue;
        }

        char currentChar = *currentCounter;
        EntryVec *newList = singleCheck(&list, currentChar);

        entryvec_free(&list);
        list = *newList;

        currentCharCounter++;
        currentCounter++;
    }

    // int lineResult = ;
    int lineResult = INT_MAX;
    for (int c = 0; c < list.size; c++)
    {
        int len = strlen(list.data[c].subStr);
        if (lineResult > len)
        {
            lineResult = len;
        }
    }

    *result = *result + lineResult;

    entryvec_free(&list);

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

    char *counter = fileBuffer;
    int totalResult = 0;

    while (*counter != '\0')
    {
        counter = singleLineResult(counter, &totalResult);
    }

    printf("answer:%d\n", totalResult);
}