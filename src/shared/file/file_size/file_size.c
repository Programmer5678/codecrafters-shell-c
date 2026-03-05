#include "../file_size/file_size.h"

int getFileSize(FILE* file) {
    
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    return fileSize;
}


