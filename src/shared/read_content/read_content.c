#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../file/file_size/file_size.h"
#include "read_content.h"


static ErrorCode allocateBuffer(size_t size, unsigned char** result) {
    *result = malloc(size);

    if (*result == NULL) {
        fprintf(stderr, "Failed to allocate memory: %s\n", strerror(errno)); 
        return ERR_FAIL;
    }

    return ERR_OK;
}

static ErrorCode openFile(const char* filePath, const char* mode, FILE** result) {

    *result = fopen(filePath, mode);
    if (*result == NULL) {
        fprintf(stderr, "Failed to open file %s: %s\n", filePath, strerror(errno));
        return ERR_FAIL;
    }
    return ERR_OK;
}


ErrorCode readContent(const char* filePath, unsigned char** result, size_t* resultLength) {

    FILE* file;
    if (openFile(filePath, "rb", &file) != ERR_OK) {
        return ERR_FAIL;
    }
    
    *resultLength = getFileSize(file);
 
    if (allocateBuffer(*resultLength , result) != ERR_OK) {
        fclose(file);
        return ERR_FAIL;
    }

    fread(*result, 1, *resultLength, file);
    fclose(file);
        
    return ERR_OK;
}

