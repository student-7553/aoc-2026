#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>

struct BaseStruct
{
    char c;
    int distance;
};

int lookup[256] = {0};

int frequency[256] = {0};

int getDistance(char base, char to)
{
    // can just map it directly should tbh
    int firstValue = lookup[base];
    if (firstValue == -1)
    {
        fprintf(stderr, "Error: value not found\n");
        exit(EXIT_FAILURE);
    }

    int secondValue = lookup[to];
    if (secondValue == -1)
    {
        fprintf(stderr, "Error: value not found\n");
        exit(EXIT_FAILURE);
    }

    if (secondValue == firstValue)
    {
        return 6;
    }

    if (secondValue > firstValue)
    {
        return secondValue - firstValue;
    }
    // first Value is figher

    return (secondValue + 6) - firstValue;

    // int firstValue = ;
}

int main(void)
{

    char currentTarget[6] = {
        'k',
        'v',
        'r',
        'g',
        'y',
        'o',
    };

    lookup['r'] = 1;
    lookup['o'] = 2;
    lookup['y'] = 3;
    lookup['g'] = 4;
    lookup['b'] = 5;
    lookup['v'] = 6;

    FILE *file = fopen("input.txt", "r");
    if (file == NULL)
    {
        perror("Error opening file");
        return 1;
    }

    int ch;

    // int ansdea = 0;
    // char currentPoint = 'r';

    while ((ch = fgetc(file)) != EOF)
    {

        char waypoint = ch;
        // int distance = getDistance(currentPoint, waypoint);

        frequency[waypoint]++;

        // answer = answer + distance;
        // currentPoint = waypoint;
    }

    fclose(file);
    int secondAnswer = 0;

    char currentChar = 'r';

    for (int c = 0; c < 6; c++)
    {
        int singleFrequency = frequency[currentTarget[c]];
        if (singleFrequency == 0)
        {
            continue;
        }

        secondAnswer = secondAnswer + ((singleFrequency - 1) * 6);
        if (c != 0)
        {
            int distance = getDistance(currentChar, currentTarget[c]);
            secondAnswer = secondAnswer + distance;
        }
        else
        {
            secondAnswer = secondAnswer + 6;
        }

        currentChar = currentTarget[c];
    }

    // printf("answer_1:%d\n", answer);
    printf("answer_2:%d\n", secondAnswer);

    return 0;
}
