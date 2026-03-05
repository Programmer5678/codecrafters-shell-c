#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../file/file_size/file_size.h"
#include "read_content.h"


static ErrorCode allocateBuffer(int size, char** out) {
    *out = malloc(size);

    if (*out == NULL) {
        fprintf(stderr, "Failed to allocate memory: %s\n", strerror(errno)); 
        return ERR_FAIL;
    }

    return ERR_OK;
}

static ErrorCode openFile(const char* filePath, const char* mode, FILE** out) {

    *out = fopen(filePath, mode);
    if (*out == NULL) {
        fprintf(stderr, "Failed to open file %s: %s\n", filePath, strerror(errno));
        return ERR_FAIL;
    }
    return ERR_OK;
}


ErrorCode readContent(const char* filePath, char** out) {

    FILE* file;
    if (openFile(filePath, "rb", &file) != ERR_OK) {
        return ERR_FAIL;
    }
    
    int fileSize = getFileSize(file);

    if (allocateBuffer(fileSize, out) != ERR_OK) {
        fclose(file);
        return ERR_FAIL;
    }

    fread(*out, 1, fileSize, file);
    fclose(file);
        
    return ERR_OK;
}