#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>

struct CurrentPair
{
    int index;
    int frequency;
};

uint64_t frequency[1000] = {0};

void handleSingleLine(uint64_t singleNumber)
{
    frequency[singleNumber]++;
}

uint64_t charToInt(char cachedChars[3])
{
    int first = (cachedChars[0] - '0') * 100;
    int second = (cachedChars[1] - '0') * 10;
    int third = (cachedChars[2] - '0');
    uint64_t result = first + second + third;

    return result;
}

void bubbleUp(struct CurrentPair *storedArray, size_t len, struct CurrentPair newNumber, int isGreater)
{
    if (isGreater)
    {
        if (storedArray[len - 1].frequency > newNumber.frequency)
        {
            return;
        }
    }
    else
    {

        if (storedArray[len - 1].frequency < newNumber.frequency)
        {
            return;
        }
    }

    storedArray[len - 1] = newNumber;

    // bubble up
    for (int counter = len - 2; counter >= 0; counter--)
    {
        if (isGreater)
        {

            if (storedArray[counter].frequency > storedArray[counter + 1].frequency)
            {
                break;
            }
        }
        else
        {

            if (storedArray[counter].frequency < storedArray[counter + 1].frequency)
            {
                break;
            }
        }
        // swap them
        struct CurrentPair storedPair = storedArray[counter];
        storedArray[counter] = storedArray[counter + 1];
        storedArray[counter + 1] = storedPair;
    }
}

int main(void)
{

    // FILE *file = fopen("input.txt", "r");
    FILE *file = fopen("input.txt", "r");
    if (file == NULL)
    {
        perror("Error opening file");
        return 1;
    }

    int ch;
    int count = 0; /* position within the current group of 4 */

    char cachedChars[3] = {' '};

    while ((ch = fgetc(file)) != EOF)
    {

        if (count >= 3)
        {
            uint64_t cachedNumber = charToInt(cachedChars);
            handleSingleLine(cachedNumber);
        }
        else
        {

            cachedChars[count] = ch;
        }

        count = (count + 1) % 4;
    }

    fclose(file);

    struct CurrentPair highestFreqArray[3] = {-1};
    for (int c = 0; c < 1000; c++)
    {
        struct CurrentPair newPair = {
            .frequency = frequency[c],
            .index = c};

        bubbleUp(highestFreqArray, 3, newPair, 1);
    }

    struct CurrentPair lowestFreqArray[3] = {
        {100000, 100000},
        {100000, 100000},
        {100000, 100000}};

    for (int c = 0; c < 1000; c++)
    {
        if (frequency[c] == 0)
        {
            continue;
        }

        struct CurrentPair newPair = {
            .frequency = frequency[c],
            .index = c};

        bubbleUp(lowestFreqArray, 3, newPair, 0);
    }

    uint64_t finalNumber = 1;

    for (int c = 0; c < 3; c++)
    {
        finalNumber = finalNumber * highestFreqArray[c].index;
    }

    printf("highest freq:%" PRIu64 "\n", finalNumber);

    uint64_t finalLowestNumber = 1;
    for (int c = 0; c < 3; c++)
    {
        finalLowestNumber = finalLowestNumber * lowestFreqArray[c].index;
    }

    printf("lowest freq:%" PRIu64 "\n", finalLowestNumber);
    return 0;
}
