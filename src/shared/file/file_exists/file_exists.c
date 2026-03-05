#include <stdio.h>
#include "file_exists.h"

int fileExists(const char *path) {
    FILE *file = fopen(path, "r"); // try opening for reading
    if (file) {
        fclose(file); // file exists, close it
        return 1;
    }
    return 0; // file doesn't exist
}