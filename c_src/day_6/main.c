#include "../helper.c"
#include "../queueInt.c"
#include "../substring.c"
#include "../vectorInt.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// depth first search into checking if it's ok
void populateStringToArray(IntVec **mainEntries, char *str) {
    char *counter = str;

    char *savedPointer = str;
    int firstInt = 0;

    int savedSize = 0;

    while (*counter != '\0') {
        switch (*counter) {
        case '-': {
            char *firstStr = substring(savedPointer, 0, counter - savedPointer);
            firstInt = atoi(firstStr);
            savedSize = mainEntries[firstInt]->size;
            savedPointer = counter + 1;
            break;
        }
        case ',': {

            char *intStr = substring(savedPointer, 0, counter - savedPointer);

            int targetInt = atoi(intStr);
            // printf("targetInt:%d\n", targetInt);

            vec_push(mainEntries[firstInt], targetInt);

            savedPointer = counter + 1;
            break;
        }
        }
        counter++;
    }

    char *intStr = substring(savedPointer, 0, counter - savedPointer);
    int targetInt = atoi(intStr);
    vec_push(mainEntries[firstInt], targetInt);

    for (int counter = savedSize; counter < mainEntries[firstInt]->size;
         counter++) {
        int targetNumber = mainEntries[firstInt]->data[counter];
        vec_push(mainEntries[targetNumber], firstInt);
    }
}

void populateArray(IntVec **mainEntries, char *fileBuffer) {

    char *counter = fileBuffer;

    char *savedPointer = counter;

    while (*counter != '\0') {

        if (*counter == '\n') {

            char *string = substring(savedPointer, 0, counter - savedPointer);

            // printf("string:%s\n", string);

            populateStringToArray(mainEntries, string);

            savedPointer = counter + 1;
        }
        counter++;
    }
    //
}

// Corners are the entries that have exactly 2 neighbours.
// Pushes the index of each corner into `corners`.
void findCorners(IntVec **mainEntries, int count, IntVec *corners) {
    for (int i = 0; i < count; i++) {
        if (mainEntries[i]->size == 2) {
            vec_push(corners, i);
        }
    }
}

// Fills `distanceMapped` (size `count`, must be zeroed by the caller) with the
// shortest distance from the corner to every entry. The corner itself is -1.
// Returns the index of the farthest entry.
int findDistanceCorner(IntVec **mainEntries, int count, int cornerIndex,
                       int *distanceMapped) {

    distanceMapped[cornerIndex] = -1;

    IntQueue que;
    queue_init(&que);

    for (int c = 0; c < mainEntries[cornerIndex]->size; c++) {
        queue_push(&que, mainEntries[cornerIndex]->data[c], 1);
    }

    while (que.size != 0) {
        QueueEntry cur;
        queue_pop(&que, &cur);

        if (distanceMapped[cur.index] == -1) {
            continue;
        }

        if (distanceMapped[cur.index] != 0 &&
            distanceMapped[cur.index] <= cur.distance) {
            continue;
        }

        distanceMapped[cur.index] = cur.distance;

        for (int c = 0; c < mainEntries[cur.index]->size; c++) {
            queue_push(&que, mainEntries[cur.index]->data[c], cur.distance + 1);
        }
    }

    // for(){
    int maxIndex = -1;
    int maxDistance = -1;

    for (int c = 0; c < count; c++) {
        if (distanceMapped[c] > maxDistance) {
            maxIndex = c;
            maxDistance = distanceMapped[c];
        }
    }

    return maxIndex;
}

// Half of the largest distance in `distanceMapped`.
int findMidDistance(int *distanceMapped, int count) {
    int maxDistance = 0;
    for (int i = 0; i < count; i++) {
        if (distanceMapped[i] > maxDistance) {
            maxDistance = distanceMapped[i];
        }
    }
    return maxDistance / 2;
}

// Midway points are the entries whose distance from the corner is exactly half
// the largest distance in `distanceMapped`. Pushes each one's index into
// `midPoints`.
void findMidPoints(int *distanceMapped, int count, IntVec *midPoints) {
    int midDistance = findMidDistance(distanceMapped, count);

    for (int i = 0; i < count; i++) {
        if (distanceMapped[i] == midDistance) {
            vec_push(midPoints, i);
        }
    }
}

// Returns the point that appears in both `a` and `b`, or -1 if there isn't
// exactly one shared point.
int findCommonPoint(IntVec *a, IntVec *b) {
    int found = -1;
    int matches = 0;

    for (size_t i = 0; i < a->size; i++) {
        for (size_t j = 0; j < b->size; j++) {
            if (a->data[i] == b->data[j]) {
                found = a->data[i];
                matches++;
            }
        }
    }

    return matches == 1 ? found : -1;
}

int main(void) {
    size_t size = 0;

    // char *fileBuffer = read_file("test.txt", &size);
    char *fileBuffer = read_file("input.txt", &size);

    IntVec *mainEntries[10000] = {NULL};
    for (int counter = 0; counter < 10000; counter++) {
        IntVec *newVec = malloc(sizeof *newVec);
        vec_init(newVec);
        mainEntries[counter] = newVec;
    }

    populateArray(mainEntries, fileBuffer);

    IntVec corners;
    vec_init(&corners);
    findCorners(mainEntries, 10000, &corners);

    for (size_t i = 0; i < corners.size; i++) {
        printf("corner:%d\n", corners.data[i]);
    }

    printf("base_corner:%d\n", corners.data[0]);

    int distanceMapped[10000] = {0};
    int cornerIndex =
        findDistanceCorner(mainEntries, 10000, corners.data[0], distanceMapped);

    printf("far_corner:%d\n", cornerIndex);

    IntVec midPoints;
    vec_init(&midPoints);
    findMidPoints(distanceMapped, 10000, &midPoints);

    // for (size_t i = 0; i < midPoints.size; i++) {
    //     printf("mid_point:%d\n", midPoints.data[i]);
    // }

    // The far corner has the same midway line as the base corner, so use one
    // of the two remaining corners to get a line that crosses it.
    int sideCorner = -1;
    for (size_t i = 0; i < corners.size; i++) {
        if (corners.data[i] != corners.data[0] &&
            corners.data[i] != cornerIndex) {
            sideCorner = corners.data[i];
            break;
        }
    }

    memset(distanceMapped, 0, sizeof distanceMapped);
    findDistanceCorner(mainEntries, 10000, sideCorner, distanceMapped);

    IntVec secondMidPoints;
    vec_init(&secondMidPoints);
    findMidPoints(distanceMapped, 10000, &secondMidPoints);

    int centre = findCommonPoint(&midPoints, &secondMidPoints);
    printf("mayve_centre:%d\n", centre);

    //
    //  findDistanceCorner(IntVec **mainEntries, int count, int cornerIndex)
    // {
}
