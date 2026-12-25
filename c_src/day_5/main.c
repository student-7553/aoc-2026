#include <stdio.h>
#include <stdlib.h>
#include "../helper.c"
#include "../substring.c"
// #include "../vectorStr.c"
#include "./vectorEntry.c"
#include <stddef.h>
#include <limits.h>

Entry getEntry(char *str)
{

    Entry tempo;
    if (*str == '*')
    {
        tempo.type = MULT;
        int firstDigit = 0;
        int result = str_to_int(str + 1, &firstDigit);
        if (result == -1)
        {
            perror("str_to_int wrong");
            exit(EXIT_FAILURE);
        }
        tempo.firstNumber = firstDigit;
        return tempo;
    }
    if (*str == '/')
    {
        tempo.type = DIVIDE;
        int firstDigit = 0;
        int result = str_to_int(str + 1, &firstDigit);
        if (result == -1)
        {
            perror("str_to_int wrong");
            exit(EXIT_FAILURE);
        }
        tempo.firstNumber = firstDigit;
        return tempo;
    }
    if (*str == 'o')
    {
        tempo.type = OCT;
        return tempo;
    }

    if (*str == 'b')
    {
        tempo.type = BKSP;
        return tempo;
    }

    char *p = strchr(str, '-');
    if (p == NULL)
    {
        tempo.type = APPEND;
        int firstDigit = 0;
        int result = str_to_int(str, &firstDigit);
        if (result == -1)
        {
            perror("str_to_int wrong");
            exit(EXIT_FAILURE);
        }
        tempo.firstNumber = firstDigit;
        return tempo;
    }
    char *firstDigitStr = substring(str, 0, p - str);
    tempo.type = REPLACE;

    int firstDigit = 0;
    int result = str_to_int(firstDigitStr, &firstDigit);
    if (result == -1)
    {
        perror("str_to_int wrong");
        exit(EXIT_FAILURE);
    }
    tempo.firstNumber = firstDigit;

    char *secondDigitStr = substring(str, p - str + 2, 1000);
    int secondDigit = 0;
    result = str_to_int(secondDigitStr, &secondDigit);
    if (result == -1)
    {
        perror("str_to_int wrong");
        exit(EXIT_FAILURE);
    }
    tempo.secondNumber = secondDigit;

    free(firstDigitStr);
    free(secondDigitStr);

    return tempo;
}

void populateVector(Vector *mainEntries, char *fileBuffer)
{
    char *counter = fileBuffer;
    char *savedPointer = NULL;

    while (*counter != '\0')
    {
        switch (*counter)
        {
        case ']':
            char *string = substring(savedPointer + 1, 0, counter - savedPointer - 1);
            Entry currentEntry = getEntry(string);
            vec_push(mainEntries, currentEntry);

            break;
        case '[':
            savedPointer = counter;
            break;
        }
        counter++;
    }
}

int to_octal_digits(int n)
{
    if (n == 0)
        return 0;

    int result = 0;
    int place = 1;

    while (n > 0)
    {
        result += (n % 8) * place;
        place *= 10;
        n /= 8;
    }
    return result;
}

// int handleReplace(int n, int target, int to)
// {
//     int newNumber = 0;
//     int current = n;
//     while (current != 0)
//     {
//         // first number
//         int c = current % 10;
//         if (c == target)
//         {
//             newNumber = (newNumber * 10) + to;
//         }
//         else
//         {
//             newNumber = (newNumber * 10) + c;
//         }
//         current = current / 10;
//     }
//     return newNumber;
// }
int handleReplace(int n, int target, int to)
{
    if (n == 0)
        return (target == 0) ? to : 0;

    int result = 0;
    int place = 1;

    while (n > 0)
    {
        int c = n % 10;
        if (c == target)
            c = to;
        result += c * place;
        place *= 10;
        n /= 10;
    }
    return result;
}

int executeCommand(int base, Entry *entry)
{
    int result = base;
    switch (entry->type)
    {
    case APPEND:
        result = (result * 10) + entry->firstNumber;
        break;
    case REPLACE:
        result = handleReplace(result, entry->firstNumber, entry->secondNumber);
        break;
    case MULT:
        result = result * entry->firstNumber;
        break;
    case DIVIDE:
        result = result / entry->firstNumber;
        break;
    case OCT:
        result = to_octal_digits(result);
        break;
    case BKSP:
        result = result / 10;
        break;
    }

    return result;
}

// void executeSingleBranch(int base, Vector *mainEntries, int remainingLoop, int resultSet[])
void executeSingleBranch(int base, Vector *mainEntries, int resultSet[])
{
    if (resultSet[base] != 0)
    {
        return;
    }

    resultSet[base] = 1;

    for (int c = 0; c < mainEntries->size; c++)
    {
        int newBase = executeCommand(base, &mainEntries->data[c]);
        if (newBase >= 10000)
        {
            newBase = base;
        }
        // executeSingleBranch(newBase, mainEntries, remainingLoop - 1, resultSet);
        executeSingleBranch(newBase, mainEntries, resultSet);
    }
}

int main(void)
{
    size_t size = 0;
    char *fileBuffer = read_file("input.txt", &size);
    // char *fileBuffer = read_file("test.txt", &size);

    Vector mainEntries;
    vec_init(&mainEntries);

    populateVector(&mainEntries, fileBuffer);

    // that number second layer
    // int secondCachedLayer[1000] = {0};
    int resultSet[10000] = {0};

    int totalResult = 0;

    int currentNumber = 0;
    executeSingleBranch(currentNumber, &mainEntries, resultSet);

    for (int c = 0; c < 10000; c++)
    {
        if (resultSet[c] != 0)
        {
            totalResult = totalResult + c;
        }
    }

    // that number second layer
    // int cachedLayer[1000] = {0};
    // unordered_maps

    printf("answer_1:%d\n", totalResult);
}