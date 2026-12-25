#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "../helper.c"
#include <stddef.h>

int getSquareCountFromSinglePoint(char **list, int gridSize, int columnCounter, int rowCounter)
{
    int result = 0;
    for (int counter = rowCounter + 1; counter < gridSize; counter++)
    {
        if (list[columnCounter][counter] == '#')
        {
            int tColumn = columnCounter + (counter - rowCounter);
            if (tColumn >= gridSize)
            {
                continue;
            }

            if (list[tColumn][rowCounter] == '#' && list[tColumn][counter] == '#')
            {
                result++;
            }
        }
    }
    return result;
}

int getRotationSquareCountFromSinglePoint(char **list, int gridSize, int columnCounter, int rowCounter)
{
    int result = 0;

    for (int cCounter = columnCounter; cCounter < gridSize; cCounter++)
    {
        for (int rCounter = rowCounter + 1; rCounter < gridSize; rCounter++)
        {
            if (list[cCounter][rCounter] == '#')
            {
                //
                int column1 = columnCounter + (rCounter - rowCounter);
                int row1 = rowCounter - (cCounter - columnCounter);
                if (column1 >= gridSize || row1 < 0)
                {
                    continue;
                }

                int column2 = cCounter + (rCounter - rowCounter);
                int row2 = rCounter - (cCounter - columnCounter);

                if (column2 >= gridSize || row2 < 0)
                {
                    continue;
                }

                if (list[column1][row1] == '#' && list[column2][row2] == '#')
                {
                    result++;
                }
            }
        }
    }

    return result;
}

int main(void)
{

    size_t size = 0;
    char *fileBuffer = read_file("input.txt", &size);
    // char *fileBuffer = read_file("test.txt", &size);

    int gridSize = 0;

    char *pointer = fileBuffer;
    while (*pointer != '\0')
    {

        // printf("print c:%c\n", *pointer);
        if (*pointer == '\n')
        {
            break;
        }
        gridSize++;
        pointer++;
    }

    char **list = malloc(gridSize * (sizeof *list));

    char *rowPointer = fileBuffer;
    for (int counter = 0; counter < gridSize; counter++)
    {
        list[counter] = rowPointer;
        rowPointer = rowPointer + (gridSize + 1);
    }
    int totalCount = 0;
    int totalCount2 = 0;
    for (int columnCounter = 0; columnCounter < gridSize; columnCounter++)
    {
        for (int rowCounter = 0; rowCounter < gridSize; rowCounter++)
        {
            if (list[columnCounter][rowCounter] == '#')
            {
                totalCount = totalCount + getSquareCountFromSinglePoint(list, gridSize, columnCounter, rowCounter);
                totalCount2 = totalCount2 + getRotationSquareCountFromSinglePoint(list, gridSize, columnCounter, rowCounter);
            }
        }
    }

    printf("answer_1:%d\n", totalCount);
    printf("answer_2:%d\n", totalCount2);
    // printf("gridSize:%d\n", gridSize);

    free(list);
    free(fileBuffer);
}