#ifndef READ_CONTENT_H
#define READ_CONTENT_H

#include "../errors.h"

ErrorCode readContent(const char* filePath, unsigned char** result, size_t* resultLength);

#endif