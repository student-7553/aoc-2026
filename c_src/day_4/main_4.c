#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "../helper.c"

static void die(const char *msg)
{
    fprintf(stderr, "error: %s\n", msg);
    exit(1);
}

// Smallest period p such that s[0..n) can be made to repeat with length p.
// fixed must have room for at least n chars; it is scratch space.
static size_t minPeriod(const char *s, size_t n, char *fixed)
{
    for (size_t p = 1; p < n; p++)
    {
        memset(fixed, 0, p); // one slot per residue class; 0 = "no letter seen yet"
        int ok = 1;

        for (size_t i = 0; i < n; i++)
        {
            if (s[i] == '?')
                continue; // wildcard: never conflicts

            size_t r = i % p; // which group position i belongs to
            if (fixed[r] == 0)
                fixed[r] = s[i]; // first real letter in this group
            else if (fixed[r] != s[i])
            {
                ok = 0; // two different letters in one group
                break;
            }
        }

        if (ok)
            return p; // first p that works is the smallest
    }
    return n; // the whole sequence as one pattern always works
}

int main(void)
{
    size_t size = 0;
    char *fileBuffer = read_file("input.txt", &size);
    // char *fileBuffer = read_file("test.txt", &size);
    if (fileBuffer == NULL)
        die("could not read input file");

    // Copy the characters, skipping '\n' and '\r' like the old loop did
    size_t len = strlen(fileBuffer);
    char *s = malloc(len + 1);
    char *fixed = malloc(len + 1);
    if (s == NULL || fixed == NULL)
        die("out of memory");

    size_t n = 0;
    for (size_t i = 0; i < len; i++)
    {
        if (fileBuffer[i] != '\n' && fileBuffer[i] != '\r')
            s[n++] = fileBuffer[i];
    }

    size_t answer = (n == 0) ? 0 : minPeriod(s, n, fixed);
    printf("answer:%zu\n", answer);

    free(s);
    free(fixed);
    free(fileBuffer); // remove if read_file doesn't return malloc'd memory
    return 0;
}