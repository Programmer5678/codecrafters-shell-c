#ifndef HASH_TEST_CASE_H
#define HASH_TEST_CASE_H

#include "../../../../shared/git_object/handler_module/git_object_handler.h"

typedef struct {

    GitObjectHandler obj;

    unsigned char* content;
    size_t contentLength;

    unsigned char* contentWithHeader;
    size_t contentWithHeaderLength;

    unsigned char* contentCompressed;
    size_t contentCompressedLength;

    char expectedHash[41];

} ObjectTestCase;

#endif