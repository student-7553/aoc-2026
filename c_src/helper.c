#include <stdio.h>
#include <stdlib.h>

char *read_file(const char *path, size_t *out_len)
{
    FILE *file = fopen(path, "r");

    if (file == NULL)
    {
        // perror("Error opening file");
        // return NULL;
        fclose(file);
        exit(EXIT_FAILURE);
    }
    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        exit(EXIT_FAILURE);
    }

    long size = ftell(file);
    if (size < 0)
    {
        fclose(file);
        exit(EXIT_FAILURE);
    }
    rewind(file);

    char *buffer = malloc(size + 1);
    if (!buffer)
    {
        fclose(file);
        exit(EXIT_FAILURE);
    }
    size_t n = fread(buffer, 1, size, file);
    fclose(file);
    if (n != size)
    {
        exit(EXIT_FAILURE);
    }
    buffer[n] = '\0';
    if(out_len){
        *out_len = n;
    }
    return buffer;
}