#include <stdlib.h>
#include <string.h>

// Returns a newly allocated copy of len characters starting at start.
// Returns NULL on failure. The caller must free the result.
char *substring(const char *src, size_t start, size_t len)
{
    size_t srcLen = strlen(src);

    if (start > srcLen)
        return NULL; // start is past the end
    if (len > srcLen - start)
        len = srcLen - start; // clamp to what's available

    char *sub = malloc(len + 1); // +1 for '\0'
    if (sub == NULL)
        return NULL;

    memcpy(sub, src + start, len);
    sub[len] = '\0';
    return sub;
}