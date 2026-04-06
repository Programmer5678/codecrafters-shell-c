#ifndef HASH_TEST_CASE_H
#define HASH_TEST_CASE_H

#include <stddef.h>

#include "../../../../shared/git_object/handler_module/git_object_handler.h"
#include "../../../../shared/errors.h"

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

ErrorCode createObjectTestCase(
    GitObjectHandler obj,
    const unsigned char* content, size_t contentLength,
    const unsigned char* contentWithHeader, size_t contentWithHeaderLength,
    const unsigned char* contentCompressed, size_t contentCompressedLength,
    const char* expectedHash,
    ObjectTestCase* result
);

bool equalsObjectTestCase(ObjectTestCase t1, ObjectTestCase t2);

void freeObjectTestCase(ObjectTestCase t);

void getContentWithHeader(ObjectTestCase t, unsigned char** result,
                   size_t* resultLen );


#endif