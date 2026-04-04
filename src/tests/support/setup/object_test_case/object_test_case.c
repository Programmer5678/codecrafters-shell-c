//
// Created by ruz on 4/3/26.
//

#include "object_test_case.h"

#include <stdlib.h>
#include <string.h>


ErrorCode createObjectTestCase(
    GitObjectHandler obj,
    const unsigned char* content, size_t contentLength,
    const unsigned char* contentWithHeader, size_t contentWithHeaderLength,
    const unsigned char* contentCompressed, size_t contentCompressedLength,
    const char* expectedHash,
    ObjectTestCase** result
)
{
    if (!content || !contentWithHeader || !contentCompressed || !expectedHash || !result) {
        return ERR_FAIL;
    }

    if (strlen(expectedHash) != 40) {
        return ERR_FAIL;
    }

    *result = malloc(sizeof(ObjectTestCase));
    if (!*result) return ERR_FAIL;

    (*result)->obj = obj;

    (*result)->contentLength = contentLength;
    (*result)->content = malloc(contentLength);
    if (!(*result)->content) goto fail;
    memcpy((*result)->content, content, contentLength);

    (*result)->contentWithHeaderLength = contentWithHeaderLength;
    (*result)->contentWithHeader = malloc(contentWithHeaderLength);
    if (!(*result)->contentWithHeader) goto fail;
    memcpy((*result)->contentWithHeader, contentWithHeader, contentWithHeaderLength);

    (*result)->contentCompressedLength = contentCompressedLength;
    (*result)->contentCompressed = malloc(contentCompressedLength);
    if (!(*result)->contentCompressed) goto fail;
    memcpy((*result)->contentCompressed, contentCompressed, contentCompressedLength);

    // Copy expected hash
    memcpy((*result)->expectedHash, expectedHash, 40);
    (*result)->expectedHash[40] = '\0';

    return ERR_OK;

    fail:
        if ((*result)->content) free((*result)->content);
        if ((*result)->contentWithHeader) free((*result)->contentWithHeader);
        if ((*result)->contentCompressed) free((*result)->contentCompressed);
        free(*result);
        *result = NULL;

    return ERR_FAIL;
}